#!/usr/bin/env python3
"""Render the lab README charts from the recorded benchmark and test output."""

import re
from dataclasses import dataclass
from io import StringIO
from pathlib import Path
from statistics import median

import matplotlib as mpl

mpl.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import StrMethodFormatter


ROOT = Path(__file__).resolve().parents[1]
PERFORMANCE_LOGS = ROOT / "performance-lab/benchmarks"
CACHE_LOG = ROOT / "cache-lab/benchmarks/individual-tests.txt"
CHARTS = ROOT / "assets/charts"

INK = "#16283C"
SECONDARY = "#45586C"
GRID = "#DFE6ED"
BASELINE = "#6C7D93"
OPTIMIZED = "#007B76"
PERFORMANCE_SETUP = "Intel Core i9-14900HX · CPU 2 · GCC -O2 -m32 · no sanitizers"

PERFORMANCE_TABLE = re.compile(
    r"^(?:Rotate|Smooth): Version = (\w+):[^\n]+\n"
    r"Dim[ \t]+([\d \t]+)Mean\n"
    r"Your CPEs[ \t]+([^\n]+)\n"
    r"Baseline CPEs[ \t]+([^\n]+)\n"
    r"Speedup[ \t]+([^\n]+)",
    re.MULTILINE,
)
TRANSPOSE_COMMAND = re.compile(r"^=== \./test-trans -M (\d+) -N (\d+) ===$", re.MULTILINE)
TRANSPOSE_MISSES = re.compile(
    r"^func [01] \((Transpose submission|Simple row-wise scan transpose)\): "
    r"hits:\d+, misses:(\d+), evictions:\d+$",
    re.MULTILINE,
)


@dataclass(frozen=True)
class Measurement:
    dimensions: tuple[int, ...]
    cpe: tuple[float, ...]
    historical_cpe: tuple[float, ...]
    historical_speedup: float


def read_performance_runs(filename):
    contents = (PERFORMANCE_LOGS / filename).read_text(encoding="utf-8")
    sections = re.split(r"^===== Run \d+ =====$", contents, flags=re.MULTILINE)[1:]
    if len(sections) != 5:
        raise ValueError(f"Expected five benchmark runs in {filename}")

    runs = []
    for section in sections:
        run = {}
        for name, dims, local, historical, speedups in PERFORMANCE_TABLE.findall(section):
            measurement = Measurement(
                tuple(map(int, dims.split())),
                tuple(map(float, local.split())),
                tuple(map(float, historical.split())),
                float(speedups.split()[-1]),
            )
            if name in run or not (
                len(measurement.dimensions) == len(measurement.cpe)
                == len(measurement.historical_cpe) > 0
            ):
                raise ValueError(f"Unexpected table for {name} in {filename}")
            run[name] = measurement
        runs.append(run)
    return runs


def paired_measurements(runs, baseline, variant):
    pairs = [(run[baseline], run[variant]) for run in runs]
    reference = pairs[0][0]
    for pair in pairs:
        for measurement in pair:
            if (measurement.dimensions, measurement.historical_cpe) != (
                reference.dimensions, reference.historical_cpe
            ):
                raise ValueError(f"Incompatible dimensions or reference CPEs for {variant}")
    return pairs


def local_speedups(pairs):
    # Dividing the paired driver means cancels the common historical baseline.
    return [variant.historical_speedup / naive.historical_speedup for naive, variant in pairs]


def read_transpose_results():
    contents = CACHE_LOG.read_text(encoding="utf-8")
    sections = TRANSPOSE_COMMAND.split(contents)[1:]
    results = []
    for cols, rows, output in zip(sections[::3], sections[1::3], sections[2::3]):
        counts = {label: int(count) for label, count in TRANSPOSE_MISSES.findall(output)}
        optimized = counts["Transpose submission"]
        if f"TEST_TRANS_RESULTS=1:{optimized}\n" not in output:
            raise ValueError(f"Missing passing transpose result for {cols}×{rows}")
        results.append((f"{cols}×{rows}", counts["Simple row-wise scan transpose"], optimized))
    if [size for size, _, _ in results] != ["32×32", "64×64", "61×67"]:
        raise ValueError("Expected the three official matrix transpose sizes")
    return results


def chart_heading(fig, title, subtitle):
    fig.text(0.065, 0.94, title, fontsize=19, fontweight="bold", va="top")
    fig.text(0.065, 0.865, subtitle, fontsize=10, color=SECONDARY, va="top")


def save_chart(fig, filename, title, description):
    svg = StringIO()
    fig.savefig(
        svg, format="svg",
        metadata={"Date": None, "Title": title, "Description": description},
    )
    plt.close(fig)
    # Matplotlib appends spaces before line breaks in SVG path attributes.
    contents = re.sub(r"[ \t]+$", "", svg.getvalue(), flags=re.MULTILINE)
    (CHARTS / filename).write_text(contents, encoding="utf-8")


def comparison_chart(title, subtitle, labels, naive, optimized, *, legend, xlabel, ylabel,
                     value_format, footer, filename):
    fig, ax = plt.subplots(figsize=(7.5, 3.85))
    fig.subplots_adjust(left=0.14, right=0.96, bottom=0.24, top=0.78)
    chart_heading(fig, title, subtitle)
    width = 0.34
    positions = range(len(labels))
    first = ax.bar([x - width / 2 for x in positions], naive, width, color=BASELINE,
                   label=legend[0])
    second = ax.bar([x + width / 2 for x in positions], optimized, width, color=OPTIMIZED,
                    label=legend[1])
    for bars in (first, second):
        ax.bar_label(bars, fmt=value_format, padding=4, fontsize=9)
    ax.set_xticks(positions, labels)
    ax.set(xlabel=xlabel, ylabel=ylabel, ylim=(0, 1.24 * max(*naive, *optimized)))
    ax.yaxis.set_major_formatter(StrMethodFormatter("{x:,.0f}"))
    ax.grid(axis="y")
    ax.legend(loc="lower left", bbox_to_anchor=(0, 1), borderaxespad=0,
              frameon=False, ncols=2, handlelength=1.15)
    fig.text(0.065, 0.047, footer, fontsize=8.5, color=SECONDARY)
    save_chart(fig, filename, title, subtitle)


def plot_cpe(runs, name, title, filename):
    pairs = paired_measurements(runs, f"naive_{name}", name)
    naive = [median(values) for values in zip(*(a.cpe for a, _ in pairs))]
    optimized = [median(values) for values in zip(*(b.cpe for _, b in pairs))]
    speedup = median(local_speedups(pairs))
    comparison_chart(
        title, f"{speedup:.2f}× local speedup across five image dimensions",
        pairs[0][0].dimensions, naive, optimized,
        legend=("Local Naive Baseline", "Optimized Kernel"),
        xlabel="Image Dimension (pixels per side)", ylabel="Cycles per Element (CPE)",
        value_format="%.1f", footer=f"Median CPE of 5 runs · {PERFORMANCE_SETUP}",
        filename=filename,
    )


def plot_progression():
    rotate_stages = (
        ("naive_rotate", "Local naive baseline"),
        ("rotate_v1", "Loop interchange"),
        ("rotate_v2", "16×16 blocking (v2)"),
        ("rotate_b4", "4×4 blocking"),
        ("rotate_b8", "8×8 blocking"),
        ("rotate_b16", "16×16 blocking (block-size sweep)"),
        ("rotate_b32", "32×32 blocking"),
        ("rotate_b64", "64×64 blocking"),
        ("rotate_b128", "128×128 blocking"),
        ("rotate_v3", "Blocking + incremental indexing"),
        ("rotate_v4", "Blocking + 4-way unrolling"),
        ("rotate_dispatch", "Adaptive block size"),
    )
    smooth_stages = (
        ("naive_smooth", "Local naive baseline"),
        ("smooth_v1", "Boundary specialization"),
        ("smooth_v2", "Unrolled interior"),
        ("smooth_v3", "Sliding window"),
        ("smooth_v4", "Column sum reuse"),
    )
    title = "Optimization Progression"
    subtitle = "Each kernel’s variants were measured alongside its local naive baseline."
    fig, axes = plt.subplots(
        2, 1, sharex=True, figsize=(7.5, 7.35),
        height_ratios=[len(rotate_stages), len(smooth_stages)],
    )
    fig.subplots_adjust(left=0.38, right=0.96, bottom=0.13, top=0.83, hspace=0.31)
    fig.text(0.065, 0.962, title, fontsize=19, fontweight="bold", va="top")
    fig.text(0.065, 0.923, subtitle, fontsize=10, color=SECONDARY, va="top")

    max_speedup = 0.0
    panels = (
        ("Rotation", "rotate-dispatch.txt", rotate_stages),
        ("Smoothing", "smooth-v4.txt", smooth_stages),
    )
    for ax, (kernel, filename, stages) in zip(axes, panels):
        runs = read_performance_runs(filename)
        baseline = stages[0][0]
        labels = [label for _, label in stages]
        ratios = [local_speedups(paired_measurements(runs, baseline, code)) for code, _ in stages]
        centers = [median(values) for values in ratios]
        minima = [min(values) for values in ratios]
        maxima = [max(values) for values in ratios]
        max_speedup = max(max_speedup, *maxima)
        error = [[m - low for m, low in zip(centers, minima)],
                 [high - m for m, high in zip(centers, maxima)]]
        positions = range(len(stages))
        ax.barh(positions, centers, height=0.59, color=[BASELINE] + [OPTIMIZED] * (len(stages) - 1),
                xerr=error, error_kw={"ecolor": INK, "elinewidth": 1, "capsize": 2})
        for pos, center, high in zip(positions, centers, maxima):
            ax.annotate(f"{center:.2f}×", xy=(high, pos), xytext=(5, 0),
                        textcoords="offset points", va="center", fontsize=8.5)
        dims = runs[0][baseline].dimensions
        ax.set_title(f"{kernel} · {dims[0]}–{dims[-1]} pixels per side", loc="left", fontsize=11,
                     fontweight="semibold", pad=8)
        ax.set_yticks(positions, labels)
        ax.invert_yaxis()
        ax.grid(axis="x")

    axes[-1].set(xlim=(0, 1.16 * max_speedup), xlabel="Local Speedup (×)")
    fig.text(0.065, 0.052, "Bars show medians; whiskers span all five paired runs.",
             fontsize=8.5, color=SECONDARY)
    fig.text(0.065, 0.026, PERFORMANCE_SETUP, fontsize=8.5, color=SECONDARY)
    save_chart(fig, "optimization-progression.svg", title, subtitle)


def plot_transpose():
    results = read_transpose_results()
    labels = [f"{size}\n{100 * (naive - opt) / naive:.2f}% fewer misses"
              for size, naive, opt in results]
    comparison_chart(
        "Matrix Transpose Cache Misses", "Misses counted by the reference cache simulator",
        labels, [naive for _, naive, _ in results], [opt for _, _, opt in results],
        legend=("Row-wise Baseline", "Optimized Transpose"), xlabel="Matrix Dimensions (M × N)",
        ylabel="Simulated Cache Misses", value_format="{:,.0f}",
        footer="Valgrind Lackey traces · direct-mapped 1 KiB cache · s=5, E=1, b=5 (32-byte blocks)",
        filename="transpose-cache-misses.svg",
    )


def main():
    CHARTS.mkdir(parents=True, exist_ok=True)
    style = {
        "font.family": "sans-serif",
        "font.sans-serif": ["DejaVu Sans"],
        "font.size": 9.5,
        "text.color": INK,
        "axes.labelcolor": INK,
        "axes.edgecolor": GRID,
        "axes.spines.top": False,
        "axes.spines.right": False,
        "axes.spines.left": False,
        "axes.axisbelow": True,
        "axes.labelpad": 8,
        "figure.facecolor": "white",
        "axes.facecolor": "white",
        "grid.color": GRID,
        "grid.linewidth": 0.7,
        "xtick.color": SECONDARY,
        "ytick.color": SECONDARY,
        "xtick.major.size": 0,
        "ytick.major.size": 0,
        "svg.fonttype": "none",
        "svg.hashsalt": "csapp-labs-charts",
    }
    with mpl.rc_context(style):
        final_runs = read_performance_runs("final-comparison.txt")
        plot_cpe(final_runs, "rotate", "Image Rotation Performance", "rotation-cpe.svg")
        plot_cpe(final_runs, "smooth", "Image Smoothing Performance", "smoothing-cpe.svg")
        plot_progression()
        plot_transpose()


if __name__ == "__main__":
    main()
