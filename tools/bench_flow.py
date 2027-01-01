"""Compare construction and s-t cut times on identical generated graphs."""
import argparse
import csv
import itertools
import math
import os
from pathlib import Path
from statistics import median
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CASES = """anti_dinic anti_fifo anti_both tributaries anti_scaling ak genrmf shared_head
shared_tail bottleneck parallel sparse dense cover grid labels random""".split()
FIELDS = "case scale seed shuffle solver round status n m value build_ns cut_ns total_ns".split()


def build(directory, acl):
    binary = Path(directory) / "bench_flow"
    args = [os.environ.get("CXX", "g++"), "-std=c++23", "-O2", "-Wall", "-Wextra"]
    if acl:
        if not (acl / "atcoder/maxflow").is_file():
            raise SystemExit("--acl must point to the directory containing atcoder/maxflow")
        args += ["-DWITH_ACL", "-I", str(acl.resolve())]
    subprocess.run([*args, ROOT / "tools/bench_flow.cpp", "-o", binary], check=True)
    return binary


def measure(command, solver, timeout):
    try:
        proc = subprocess.run([*command, solver], text=True, capture_output=True, timeout=timeout)
    except subprocess.TimeoutExpired:
        return "timeout", ()
    if proc.returncode:
        print(*command[1:], solver, proc.stderr.strip(), file=sys.stderr)
        return f"exit({proc.returncode})", ()
    n, m, value, build_ns, cut_ns = map(int, proc.stdout.split())
    return "ok", (n, m, value, build_ns, cut_ns, build_ns + cut_ns)


def compare(binary, config, args, writer):
    command = [binary, *map(str, config)]
    solvers = ["dinic", "fifo", "hybrid", "hpf"] + (["acl"] if args.acl else [])
    samples = {s: [] for s in solvers}
    failed = {}
    reference = None
    for r in range(args.repeat):
        # 毎回先頭を変え、同一実装だけが常に先に動くのを避ける。
        i = r % len(solvers)
        for solver in solvers[i:] + solvers[:i]:
            if solver in failed:
                continue
            status, result = measure(command, solver, args.timeout)
            if result:
                if reference is None:
                    reference = result[:3]
                if reference != result[:3]:
                    status = "mismatch"
                    print(config, solver, reference, "!=", result[:3], file=sys.stderr)
            if writer:
                writer.writerow([*config, solver, r + 1, status, *(result or [""] * 6)])
            if status != "ok":
                failed[solver] = status
            else:
                samples[solver].append(result[-1])
    return {s: failed[s] if s in failed else median(samples[s]) for s in solvers}


def update_worst(worst, config, times):
    if any(isinstance(t, str) or t <= 0 for t in times.values()):
        return False
    best = min(times.values())
    for solver, elapsed in times.items():
        ratio = elapsed / best
        if solver not in worst or ratio > worst[solver][0]:
            worst[solver] = ratio, config
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cases", nargs="+", choices=CASES, default=CASES)
    parser.add_argument("--scale", type=int, nargs="+", choices=range(1, 9), default=[1])
    parser.add_argument("--seed", type=int, nargs="+", default=[5489])
    parser.add_argument("--shuffle", action="store_true", help="permute edges after generation")
    parser.add_argument("--repeat", type=int, default=5)
    parser.add_argument("--timeout", type=float, default=10, help="seconds per process")
    parser.add_argument("--acl", type=Path, help="include root for optional ACL comparison")
    parser.add_argument("--csv", type=Path, help="new CSV path for raw measurements")
    parser.add_argument("--dump", choices=CASES, help="print a single graph instead of timing")
    args = parser.parse_args()
    if not math.isfinite(args.timeout) or args.timeout <= 0 or args.repeat < 1:
        parser.error("timeout and repeat must be positive")
    if any(not 0 <= seed < 2**32 for seed in args.seed):
        parser.error("seed must be a uint32")
    if args.dump and (args.csv or len(args.scale) != 1 or len(args.seed) != 1):
        parser.error("--dump needs a single scale and seed and no --csv")
    cache = ROOT / ".cache"
    cache.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=cache) as work:
        binary = build(work, args.acl)
        shuffle = int(args.shuffle)
        if args.dump:
            subprocess.run([binary, args.dump, str(args.scale[0]), str(args.seed[0]),
                            str(shuffle), "dump"], check=True)
            return 0
        output = args.csv.open("x", newline="", encoding="utf-8") if args.csv else None
        try:
            writer = csv.writer(output) if output else None
            if writer:
                writer.writerow(FIELDS)
            print("case scale seed shuffle dinic_ms fifo_ms hybrid_ms hpf_ms" + (" acl_ms" if args.acl else ""))
            failed = False
            worst = {}
            for config in itertools.product(args.cases, args.scale, args.seed, [shuffle]):
                times = compare(binary, config, args, writer)
                row = [t if isinstance(t, str) else f"{t / 1e6:.3f}" for t in times.values()]
                print(*config, *row, flush=True)
                if output:
                    output.flush()
                failed |= not update_worst(worst, config, times)
            for solver, (ratio, config) in worst.items():
                print("# worst/best", solver, f"{ratio:.2f}x", *config)
            return int(failed)
        finally:
            if output:
                output.close()


if __name__ == "__main__":
    sys.exit(main())
