#!/usr/bin/env python3
"""Построение графиков по data/benchmarks.csv (запустите benchmark после сборки)."""

import csv
from pathlib import Path

import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parents[1]
CSV = ROOT / "data" / "benchmarks.csv"
OUT = ROOT / "report" / "plots"


def load():
    rows = []
    with CSV.open() as f:
        for row in csv.DictReader(f):
            rows.append(row)
    return rows


def plot_metric(rows, metric, title, filename):
    kinds = sorted({r["kind"] for r in rows})
    algos = sorted({r["algorithm"] for r in rows})
    fig, axes = plt.subplots(1, len(kinds), figsize=(5 * len(kinds), 4), sharey=True)
    if len(kinds) == 1:
        axes = [axes]
    for ax, kind in zip(axes, kinds):
        for algo in algos:
            pts = sorted(
                ((int(r["size"]), float(r[metric])) for r in rows if r["kind"] == kind and r["algorithm"] == algo),
                key=lambda x: x[0],
            )
            if not pts:
                continue
            xs, ys = zip(*pts)
            ax.plot(xs, ys, marker="o", label=algo, linewidth=1)
        ax.set_title(kind)
        ax.set_xlabel("n")
        ax.grid(True, alpha=0.3)
    axes[0].set_ylabel(metric)
    handles, labels = axes[-1].get_legend_handles_labels()
    fig.legend(handles, labels, loc="upper center", ncol=3, bbox_to_anchor=(0.5, 1.08))
    fig.suptitle(title)
    fig.tight_layout()
    OUT.mkdir(parents=True, exist_ok=True)
    fig.savefig(OUT / filename, dpi=150, bbox_inches="tight")
    plt.close(fig)


def main():
    if not CSV.exists():
        print(f"Сначала запустите: ./build/benchmark  (ожидается {CSV})")
        return
    rows = load()
    plot_metric(rows, "time_ms", "Время сортировки (мс)", "time.png")
    plot_metric(rows, "comparisons", "Посимвольные сравнения", "comparisons.png")
    print(f"Графики сохранены в {OUT}")


if __name__ == "__main__":
    main()
