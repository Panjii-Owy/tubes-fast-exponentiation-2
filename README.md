# Berapa Bulan Sampai Target Kunjungan? Perpangkatan Cepat (Iteratif) vs Perpangkatan Biasa (Rekursif)

Tugas Besar Analisis Kompleksitas Algoritma (Semester Ganjil 2026/2027).

**Masalah:** memproyeksikan kunjungan destinasi wisata dengan model pertumbuhan eksponensial
`V(n) = V0 * (1 + r)^n` dan menentukan berapa bulan sampai target kunjungan tercapai, memakai data
Indonesia Tourism Destination (Kaggle). Ukuran masukan yang divariasikan adalah **target kunjungan**.

| Algoritma | Cara menghitung (1 + r)^n | Satu perpangkatan | Mencari bulan target (n* bulan) |
|---|---|---|---|
| Iteratif | perpangkatan **cepat**: kuadratkan dan kalikan dengan loop | Θ(log n) | Θ(n* log n*) |
| Rekursif | perpangkatan **biasa**: g^n = g × g^(n−1) | Θ(n) | Θ(n*²) |

Penjelasan, relasi rekurens, dan analisisnya ada di [docs/ANALISIS.md](docs/ANALISIS.md).

## Aplikasi (web)

Folder `docs/` berisi aplikasi web satu halaman (HTML + JavaScript, tanpa instalasi dan tanpa internet):

1. Antarmuka utama (masukan, cara menghitung, hasil)
2. Pilih algoritma **iteratif**, **rekursif**, atau bandingkan keduanya
3. Tentukan **ukuran masukan** berupa daftar target kunjungan
4. **Tabel** perbandingan running time dan jumlah perkalian, bisa diunduh sebagai CSV
5. **Grafik** running time (atau jumlah perkalian) terhadap target

**Cara membuka di Mac:** klik dua kali `docs/index.html`. **Online:** GitHub Pages, folder `/docs` (Settings > Pages).

**Uji kebenaran:** `node docs/test_algoritma.js` (butuh Node.js).

## Data

`data/tourism_with_id.csv` dan `data/tourism_rating.csv` (Kaggle, A. Prabowo:
https://www.kaggle.com/datasets/aprabowo/indonesia-tourism-destination). Dataset tidak memuat jumlah kunjungan,
jadi `V0` diproksikan dengan **jumlah rating per destinasi**. Laju `r` dan target adalah parameter di aplikasi
(default 5% per bulan dan 1000 kunjungan). `docs/data.js` adalah ringkasan 437 destinasi dari dataset itu (id, nama, kota, kategori, V0).

## Alat bantu tambahan (C++)

Folder `src/`, `tests/`, `Makefile`, dan `jalankan.sh` berisi program C++ baris perintah yang membandingkan
perpangkatan iteratif naif dan iteratif cepat. Dipakai sebagai pembanding independen, bukan bagian utama tugas.
Tekan Cmd+Shift+B di VS Code untuk menjalankannya.

## Tautan pengumpulan

- Source code: (https://github.com/Panjii-Owy/tubes-fast-exponentiation-2)
- Aplikasi online: (https://panjii-owy.github.io/tubes-fast-exponentiation-2/)
- Laporan: dikumpulkan lewat LMS
- Video presentasi: (https://youtu.be/nJHEuLNJf0A)
