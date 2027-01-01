"""Build and compare the fixed-demand cost scaling prototype with ACL."""
import argparse
from pathlib import Path
from statistics import median
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CASES = "small_flow sparse dense transport random bulk grid".split()
SWEEP = ["sparse_100", "sparse_250", "sparse_500", "sparse_1000", "sparse_2500"]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--acl", type=Path, default=ROOT.parent)
    parser.add_argument("--seed", type=int, default=5489)
    parser.add_argument("--repeat", type=int, default=3)
    parser.add_argument("--cases", nargs="+", choices=CASES + SWEEP, default=CASES)
    args = parser.parse_args()
    if args.repeat < 1 or not 0 <= args.seed < 2**32:
        parser.error("invalid repeat or seed")
    cache = ROOT / ".cache"
    cache.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=cache) as work:
        binary = Path(work) / "mcf"
        subprocess.run(["g++", "-std=c++23", "-O2", "-Wall", "-Wextra", "-I", args.acl,
                        ROOT / "tools/bench_mcf.cpp", "-o", binary], check=True)
        subprocess.run([binary, "check"], check=True, timeout=30)
        print("case n m demand cost acl_ms[min,max] scaling_ms[min,max] global_ms[min,max]", flush=True)
        for case in args.cases:
            expected = None
            samples = {"acl": [], "scaling": [], "global": []}
            solvers = list(samples)
            for i in range(args.repeat):
                offset = i % len(solvers)
                for solver in solvers[offset:] + solvers[:offset]:
                    result = subprocess.check_output(
                        [binary, case, str(args.seed), solver], text=True, timeout=60)
                    *fields, ms = result.split()
                    if expected is not None and expected != fields:
                        raise RuntimeError(f"{case} mismatch {expected} vs {fields}")
                    expected = fields
                    samples[solver].append(float(ms))
            print(case, *expected, *(f"{median(t):.2f}[{min(t):.2f},{max(t):.2f}]"
                                    for t in samples.values()), flush=True)


if __name__ == "__main__":
    main()
