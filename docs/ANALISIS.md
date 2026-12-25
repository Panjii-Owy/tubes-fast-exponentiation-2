# Analisis Kompleksitas: Perpangkatan Cepat (Iteratif) vs Perpangkatan Biasa (Rekursif)

Persoalan: berapa bulan n* yang dibutuhkan suatu destinasi untuk mencapai target kunjungan T pada model
`V(n) = V0 * (1 + r)^n`. Satuan biaya: satu perkalian `double` dihitung O(1). Misal `g = 1 + r`.

## Menghitung g^n

**Iteratif (perpangkatan cepat)**

```
hasil <- 1; basis <- g
selama n > 0:
    jika n ganjil: hasil <- hasil * basis
    n <- floor(n / 2)
    jika n > 0: basis <- basis * basis
```

Tiap putaran membagi n dengan dua, jadi ada `floor(log2 n) + 1` putaran dengan paling banyak 2 perkalian.
Jumlah perkalian = `popcount(n) + floor(log2 n)`, jadi `T(n) = Θ(log n)`. Contoh n = 13 (biner 1101): 3 + 3 = 6 perkalian.

**Rekursif (perpangkatan biasa)**

```
pangkat(g, n):
    jika n = 0: kembalikan 1
    kembalikan g * pangkat(g, n - 1)
```

Relasi rekurens `T(n) = T(n-1) + c`, `T(0) = c0`. Substitusi berulang: `T(n) = T(n-k) + k*c`; berhenti saat k = n,
sehingga `T(n) = c*n + c0 = Θ(n)`. Tepat n perkalian. Kedalaman rekursi n, jadi ruang tumpukan O(n).

## Mencari bulan mencapai target

Periksa n = 1, 2, 3, ... sampai `V0 * g^n >= T`, dengan g^n dihitung oleh algoritma yang dipilih.
Bulan yang dibutuhkan `n* = ceil( ln(T/V0) / ln(1+r) )`, tumbuh logaritmik terhadap target T.

- Iteratif: `Σ_{n=1..n*} Θ(log n) = Θ(n* log n*)`.
- Rekursif: `Σ_{n=1..n*} n = n*(n*+1)/2 = Θ(n*²)`.

| | Iteratif (cepat) | Rekursif (biasa) |
|---|---|---|
| Satu perpangkatan g^n | Θ(log n) | Θ(n) |
| Mencari bulan target (n* bulan) | Θ(n* log n*) | Θ(n*²) |
| Ruang | O(1) | O(n) |

## Catatan pengukuran

- Ukuran masukan yang divariasikan adalah target kunjungan (100, 1.000, ..., 10^15). Karena n* tumbuh pelan terhadap target,
  perbedaan waktu baru membesar pada target yang sangat besar atau laju r yang kecil.
- Running time diukur di peramban: median dari 3 percobaan, tiap percobaan mengulang pemanggilan sampai >= 10 ms.
- Jumlah perkalian tidak bergantung mesin, sedangkan waktu bergantung perangkat.
- Aplikasi membatasi r >= 1% dan target <= 10^15 agar kedalaman rekursi (maksimum sekitar 3.200) aman dari stack overflow peramban.
