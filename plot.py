import os
import sys
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

CSV = sys.argv[1] if len(sys.argv) > 1 else "results.csv"
OUTDIR = sys.argv[2] if len(sys.argv) > 2 else "plots"

os.makedirs(OUTDIR, exist_ok=True)

ALGOS = [
    ("std_quicksort", "Std QuickSort",    "tab:red",    "-",  "o"),
    ("std_mergesort", "Std MergeSort",    "tab:orange", "-",  "s"),
    ("string_qsort",  "Ternary StrQSort", "tab:blue",   "-",  "^"),
    ("string_msort",  "LCP StrMergeSort", "tab:cyan",   "-",  "D"),
    ("msd_radix",     "MSD Radix",        "tab:green",  "-",  "v"),
    ("msd_radix_qs",  "MSD Radix + QSort","tab:purple", "-",  "*"),
]
ARRAY_TYPES = [
    ("random",  "Случайный массив"),
    ("reverse", "Обратно отсортированный"),
    ("almost",  "Почти отсортированный"),
    ("prefix",  "С общими префиксами"),
]

df = pd.read_csv(CSV)


def plot_metric(metric: str, ylabel: str, suffix: str):
    fig, axes = plt.subplots(2, 2, figsize=(13, 9))
    for ax, (atype, atitle) in zip(axes.flat, ARRAY_TYPES):
        sub = df[df["array_type"] == atype]
        for algo, label, color, ls, marker in ALGOS:
            row = sub[sub["algorithm"] == algo].sort_values("n")
            ax.plot(row["n"], row[metric], label=label, color=color, linestyle=ls,
                    marker=marker, markersize=4, linewidth=1.4)
        ax.set_title(atitle, fontsize=11)
        ax.set_xlabel("Размер массива n")
        ax.set_ylabel(ylabel)
        ax.grid(True, alpha=0.3)
        ax.set_xlim(0, 3100)
    handles, labels = axes[0, 0].get_legend_handles_labels()
    fig.legend(handles, labels, loc="lower center", ncol=6, frameon=False, fontsize=9)
    fig.suptitle(f"{ylabel} в зависимости от размера массива", fontsize=13)
    fig.tight_layout(rect=[0, 0.05, 1, 0.97])
    out = os.path.join(OUTDIR, f"performance_{suffix}.png")
    fig.savefig(out)
    plt.close(fig)
    print("wrote", out)


def plot_metric_log(metric: str, ylabel: str, suffix: str):
    fig, axes = plt.subplots(2, 2, figsize=(13, 9))
    for ax, (atype, atitle) in zip(axes.flat, ARRAY_TYPES):
        sub = df[df["array_type"] == atype]
        for algo, label, color, ls, marker in ALGOS:
            row = sub[sub["algorithm"] == algo].sort_values("n")
            ax.plot(row["n"], row[metric], label=label, color=color, linestyle=ls,
                    marker=marker, markersize=4, linewidth=1.4)
        ax.set_title(atitle, fontsize=11)
        ax.set_xlabel("Размер массива n")
        ax.set_ylabel(ylabel + " (log)")
        ax.set_yscale("log")
        ax.grid(True, which="both", alpha=0.3)
        ax.set_xlim(0, 3100)
    handles, labels = axes[0, 0].get_legend_handles_labels()
    fig.legend(handles, labels, loc="lower center", ncol=6, frameon=False, fontsize=9)
    fig.suptitle(f"{ylabel} (логарифмическая шкала)", fontsize=13)
    fig.tight_layout(rect=[0, 0.05, 1, 0.97])
    out = os.path.join(OUTDIR, f"performance_{suffix}_log.png")
    fig.savefig(out)
    plt.close(fig)
    print("wrote", out)


plot_metric("time_us", "Время (мкс)", "time")
plot_metric("char_ops", "Кол-во символьных операций", "ops")
plot_metric_log("time_us", "Время (мкс)", "time")
plot_metric_log("char_ops", "Кол-во символьных операций", "ops")

pivot = df[df["n"] == 3000].pivot(index="array_type", columns="algorithm", values="time_us")
pivot = pivot[[a[0] for a in ALGOS]].reindex([a[0] for a in ARRAY_TYPES])
print("\nMedian time at n=3000 (us):\n", pivot.round(1).to_string())

pivot_ops = df[df["n"] == 3000].pivot(index="array_type", columns="algorithm", values="char_ops")
pivot_ops = pivot_ops[[a[0] for a in ALGOS]].reindex([a[0] for a in ARRAY_TYPES])
print("\nMedian char-ops at n=3000:\n", pivot_ops.to_string())