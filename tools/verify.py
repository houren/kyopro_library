"""Compile and execute tests with normal includes and as submissions."""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from expand import ROOT, expand


def check_names():
    snake = re.compile(r"[a-z][a-z0-9]*(?:_[a-z0-9]+)*")
    for directory in ("library", "test"):
        for path in (ROOT / directory).rglob("*.cpp"):
            if not snake.fullmatch(path.stem):
                sys.exit(f"{path}: use snake_case for filenames")
            for i, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
                match = re.search(r"(?:^|>)\s*struct\s+(\w+)", line)
                if match and not snake.fullmatch(match[1]):
                    sys.exit(f"{path}:{i}: use snake_case for struct {match[1]}")


def verify(pattern, sanitize):
    check_names()
    subprocess.run([sys.executable, ROOT / "tools/test_expand.py"], check=True)
    tests = sorted((ROOT / "test").glob("*.cpp"))
    tests = [p for p in tests if pattern in p.stem]
    if not tests:
        sys.exit("No matching test/*.cpp")
    flags = [os.environ.get("CXX", "g++"), "-std=c++23", "-O2", "-Wall", "-Wextra"]
    if sanitize:
        flags += ["-fsanitize=undefined", "-fno-sanitize-recover=undefined"]
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        binary = work / "test.exe"
        for test in tests:
            for mode in ("include", "expanded"):
                print(f"[{mode}] {test.name}", flush=True)
                if mode == "include":
                    source = test
                    options = ["-I", str(ROOT)]
                else:
                    source = work / "submission.cpp"
                    source.write_text(expand(test), encoding="utf-8")
                    options = []
                subprocess.run([*flags, *options, source, "-o", binary], cwd=work, check=True)
                subprocess.run([binary], cwd=work, check=True, timeout=30)
    print(f"OK: {len(tests)} tests in both modes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("pattern", nargs="?", default="", help="test filename substring")
    parser.add_argument("--sanitize", action="store_true")
    parser.add_argument("--staged", action="store_true", help="verify a clean copy of the Git index")
    args = parser.parse_args()
    try:
        if args.staged:
            with tempfile.TemporaryDirectory() as tmp:
                subprocess.run(["git", "checkout-index", "--all", "--prefix=" + Path(tmp).as_posix() + "/"],
                               cwd=ROOT, check=True)
                command = [sys.executable, "tools/verify.py", args.pattern]
                if args.sanitize:
                    command.append("--sanitize")
                subprocess.run(command, cwd=tmp, check=True)
        else:
            verify(args.pattern, args.sanitize)
    except (OSError, ValueError, subprocess.SubprocessError) as exc:
        sys.exit(str(exc))
