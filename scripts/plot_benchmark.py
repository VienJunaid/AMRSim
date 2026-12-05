#!/usr/bin/env python3
"""Plot AMRSim benchmark results.

Usage: python3 scripts/plot_benchmark.py results/bench.csv
Writes results/tick_time.png and results/speedup.png next to the CSV.
"""
import csv
import os
import sys
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")  # no display needed (PACE-ICE compute nodes)
import matplotlib.pyplot as plt


def load(path):
    rows = []
    with open(path, newline="") as f:
        for r in csv.DictReader(f):
            rows.append({
                "robots": int(r["robots"]),
                "threads": int(r["threads"]),
                "mean_ms": float(r["mean_ms"]),
                "speedup": float(r["speedup"]),
            })
    return rows


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "results/bench.csv"
    rows = load(path)
    out_dir = os.path.dirname(path) or "."

    by_threads = defaultdict(list)   # threads -> [(robots, mean_ms)]
    by_robots = defaultdict(list)    # robots  -> [(threads, speedup)]
    for r in rows:
        by_threads[r["threads"]].append((r["robots"], r["mean_ms"]))
        by_robots[r["robots"]].append((r["threads"], r["speedup"]))

    # 1) Tick time vs. robot count, one line per thread count
    plt.figure(figsize=(7, 4.5))
    for t in sorted(by_threads):
        pts = sorted(by_threads[t])
        label = "serial (1 thread)" if t == 1 else f"{t} threads"
        plt.plot([p[0] for p in pts], [p[1] for p in pts], marker="o", label=label)
    plt.xlabel("Number of robots")
    plt.ylabel("Mean tick time (ms)")
    plt.title("AMRSim tick time vs. fleet size")
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(out_dir, "tick_time.png"), dpi=150)

    # 2) Speedup vs. thread count, one line per robot count
    plt.figure(figsize=(7, 4.5))
    for n in sorted(by_robots):
        pts = sorted(by_robots[n])
        plt.plot([p[0] for p in pts], [p[1] for p in pts], marker="o", label=f"{n} robots")
    max_t = max(r["threads"] for r in rows)
    plt.plot([1, max_t], [1, max_t], "k--", alpha=0.4, label="ideal")
    plt.xlabel("Threads")
    plt.ylabel("Speedup vs. serial")
    plt.title("AMRSim speedup from the thread pool")
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(out_dir, "speedup.png"), dpi=150)
    print(f"Wrote {out_dir}/tick_time.png and {out_dir}/speedup.png")


if __name__ == "__main__":
    main()