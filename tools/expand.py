"""Inline kyopro_library includes only. Run from any directory."""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LIB = ROOT / "library"
REPO_URL = "https://github.com/houren/kyopro_library"
INCLUDE = re.compile(r'^\s*#\s*include\s*(?:"([^"]+)"|<([^>]+)>)\s*(?://.*)?$')


def expand(source: Path, *, repo_link: bool = True) -> str:
    seen = set()

    def inline(path: Path) -> str:
        result = []
        for number, line in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
            if path != source and line.strip() == "#pragma once":
                continue
            match = INCLUDE.match(line)
            if not match:
                result.append(line)
                continue
            name = match[1] or match[2]
            if name.startswith("kyopro_library/library/"):
                target = ROOT / name[len("kyopro_library/"):]
            elif name.startswith("library/"):
                target = ROOT / name
            elif match[1] and (path != source or name.startswith("../library/")):
                target = path.parent / name
            else:
                result.append(line)
                continue
            target = target.resolve()
            if not target.is_relative_to(LIB) or not target.is_file():
                raise ValueError(f"{path}:{number}: invalid library include: {name}")
            if target not in seen:
                if repo_link and not seen:
                    result.append(f"// {REPO_URL}")
                seen.add(target)
                result.append(inline(target))
        return "\n".join(result)

    return inline(source) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("-o", "--output", type=Path)
    parser.add_argument("--no-repo-link", action="store_true",
                        help="omit the repository link before the first expanded include")
    args = parser.parse_args()
    try:
        code = expand(args.source.resolve(), repo_link=not args.no_repo_link)
        if args.output:
            path = args.output.resolve()
            if path == args.source.resolve() or path.is_relative_to(LIB):
                parser.error("choose an output outside library/ distinct from the source")
            path.write_text(code, encoding="utf-8")
        else:
            sys.stdout.buffer.write(code.encode("utf-8"))
    except (OSError, ValueError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
