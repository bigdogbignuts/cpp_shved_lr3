# QuickSort vs сортировка вставками

import argparse
import csv

import matplotlib.pyplot as plt

parser = argparse.ArgumentParser()
parser.add_argument("csv_file")
parser.add_argument("--threshold", type=int)
parser.add_argument("--machine", default="Xiaomi Redmi G 2021")
parser.add_argument("--out", default="threshold.png")
args = parser.parse_args()

info, n, quick, ins = [], [], [], []
with open(args.csv_file, encoding="utf-8") as f:
    rows = []
    for line in f:
        if line.startswith("#"):
            info.append(line[1:].strip())
        elif line.strip():
            rows.append(line)
for row in csv.DictReader(rows):
    n.append(int(row["n"]))
    quick.append(float(row["quick_ns"]))
    ins.append(float(row["insertion_ns"]))

cross = None
for i in range(len(n) - 2):
    if all(quick[k] < ins[k] for k in range(i, i + 3)):
        cross = n[i]
        break

plt.figure(figsize=(9, 5.5))
plt.plot(n, quick, label="QuickSort")
plt.plot(n, ins, label="Insertion Sort")

if cross is not None:
    plt.axvline(cross, color="gray", linestyle=":", label=f"Пересечение: n = {cross}")
if args.threshold is not None:
    plt.axvline(args.threshold, color="red", linestyle="--", label=f"Выбранный порог: {args.threshold}")

plt.xlabel("Размер массива, элементов")
plt.ylabel("Время одной сортировки, нс")
title = "QuickSort vs Insertion"
if args.machine:
    title += f" — {args.machine}"
plt.title(title)
plt.grid(alpha=0.3)
plt.legend()
plt.figtext(0.01, 0.01, " | ".join(info), fontsize=7, color="gray")
plt.tight_layout(rect=(0, 0.03, 1, 1))
plt.savefig(args.out, dpi=120)

print("Пересечение:", cross if cross is not None else "не найдено в диапазоне")
