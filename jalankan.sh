#!/bin/bash
# Jalankan semuanya sekaligus: uji -> hitung dataset + benchmark -> buat grafik.
# Pemakaian:  bash jalankan.sh            (pakai folder data/)
#             bash jalankan.sh tests/sample   (coba dengan data contoh)
set -e
cd "$(dirname "$0")"
DATA="${1:-data}"

if ! command -v make >/dev/null 2>&1 || ! command -v c++ >/dev/null 2>&1; then
  echo "Compiler belum ada. Jalankan dulu di Terminal:  xcode-select --install"
  echo "Setelah selesai terpasang, jalankan ulang."
  exit 1
fi

if [ ! -f "$DATA/tourism_with_id.csv" ] || [ ! -f "$DATA/tourism_rating.csv" ]; then
  echo "Dataset belum ada di folder '$DATA'."
  echo "Unduh dari https://www.kaggle.com/datasets/aprabowo/indonesia-tourism-destination"
  echo "lalu taruh tourism_with_id.csv dan tourism_rating.csv di folder data/ (drag ke sidebar VS Code)."
  exit 1
fi

echo ">>> 1/3 Uji kebenaran"
make -s test
echo
echo ">>> 2/3 Hitung dataset + benchmark (bagian benchmark butuh sekitar 1 menit)"
make -s build/tubes
./build/tubes --data "$DATA" --out results
echo
echo ">>> 3/3 Buat grafik"
if python3 -c "import matplotlib" >/dev/null 2>&1; then
  PY=python3
else
  echo "(memasang matplotlib di .venv, sekali saja)"
  python3 -m venv .venv
  ./.venv/bin/pip install -q matplotlib
  PY=./.venv/bin/python
fi
$PY scripts/plot.py results
echo
echo "SELESAI. Hasil ada di folder results/ (CSV dan grafik PNG)."
if command -v open >/dev/null 2>&1; then open results; fi
