#!/usr/bin/env python3
"""Buat grafik dari hasil benchmark.  Pemakaian: python3 scripts/plot.py [folder_hasil]
Butuh:  pip3 install matplotlib
"""
import csv
import math
import os
import sys

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

d = sys.argv[1] if len(sys.argv) > 1 else "results"


def baca(nama):
    with open(os.path.join(d, nama), newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


# ---- Grafik 1: perpangkatan modular (n besar) ----
rows = baca("benchmark_pangkat_modular.csv")
n = [float(r["n"]) for r in rows]
fig, ax = plt.subplots(1, 2, figsize=(11, 4.2))
ax[0].loglog(n, [float(r["op_naif"]) for r in rows], "o-", label="Naif  O(n)")
ax[0].loglog(n, [float(r["op_cepat"]) for r in rows], "s-", label="Cepat  O(log n)")
ax[0].set_xlabel("eksponen n")
ax[0].set_ylabel("jumlah perkalian")
ax[0].set_title("Jumlah perkalian")
ax[0].legend()
ax[0].grid(True, which="both", alpha=0.3)
ax[1].loglog(n, [float(r["ns_naif"]) for r in rows], "o-", label="Naif  O(n)")
ax[1].loglog(n, [float(r["ns_cepat"]) for r in rows], "s-", label="Cepat  O(log n)")
ax[1].set_xlabel("eksponen n")
ax[1].set_ylabel("waktu (ns)")
ax[1].set_title("Waktu eksekusi")
ax[1].legend()
ax[1].grid(True, which="both", alpha=0.3)
fig.suptitle("Perpangkatan base^n mod (10^9+7)")
fig.tight_layout()
fig.savefig(os.path.join(d, "grafik_pangkat_modular.png"), dpi=200)

# ---- Grafik 2: waktu mencapai target ----
rows = baca("benchmark_waktu_target.csv")
t = [float(r["t_cepat"]) for r in rows]
fig, ax = plt.subplots(1, 2, figsize=(11, 4.2))
ax[0].loglog(t, [float(r["op_naif"]) for r in rows], "o-", label="Naif  O(t)")
ax[0].loglog(t, [float(r["op_cepat"]) for r in rows], "s-", label="Cepat  O(log t)")
ax[0].set_xlabel("t (bulan sampai target)")
ax[0].set_ylabel("jumlah perkalian")
ax[0].set_title("Jumlah perkalian")
ax[0].legend()
ax[0].grid(True, which="both", alpha=0.3)
ax[1].loglog(t, [float(r["ns_naif"]) for r in rows], "o-", label="Naif  O(t)")
ax[1].loglog(t, [float(r["ns_cepat"]) for r in rows], "s-", label="Cepat  O(log t)")
ax[1].set_xlabel("t (bulan sampai target)")
ax[1].set_ylabel("waktu (ns)")
ax[1].set_title("Waktu eksekusi")
ax[1].legend()
ax[1].grid(True, which="both", alpha=0.3)
fig.suptitle("Mencari waktu mencapai target pada V(t) = V0 (1+r)^t")
fig.tight_layout()
fig.savefig(os.path.join(d, "grafik_waktu_target.png"), dpi=200)

# ---- Grafik 3: sebaran waktu mencapai target untuk seluruh destinasi ----
rows = baca("hasil_destinasi.csv")
ts = [int(r["t_cepat"]) for r in rows]
target = rows[0]["Target"] if rows else "?"
fig, ax = plt.subplots(figsize=(6.5, 4.2))
ax.hist(ts, bins=min(30, max(5, len(set(ts)))), edgecolor="white")
ax.set_xlabel("bulan sampai mencapai target")
ax.set_ylabel("jumlah destinasi")
ax.set_title("Sebaran waktu mencapai target %s kunjungan (%d destinasi)" % (target, len(ts)))
fig.tight_layout()
fig.savefig(os.path.join(d, "grafik_sebaran_destinasi.png"), dpi=200)

print("Grafik tersimpan di", d)
