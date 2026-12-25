// algoritma.js (versi sederhana)
// Model: V(n) = V0 * (1 + r)^n.   g = 1 + r.
// Dua algoritma untuk menghitung g^n:
//   - Iteratif : perpangkatan CEPAT (kuadratkan dan kalikan, pakai loop)  -> Theta(log n)
//   - Rekursif : perpangkatan BIASA, g^n = g * g^(n-1)                    -> Theta(n)
// Persoalan: cari bulan n terkecil dengan V0 * g^n >= target.
// Caranya sama untuk keduanya: periksa n = 1, 2, 3, ... dan hitung g^n dengan algoritma yang dipilih.
// Tiap algoritma punya versi biasa (untuk diukur waktunya) dan versi "Hitung" (menghitung jumlah perkalian).
(function (root, factory) {
  if (typeof module === "object" && module.exports) module.exports = factory();
  else root.Algo = factory();
})(typeof self !== "undefined" ? self : this, function () {
  "use strict";

  // ---------- ITERATIF: perpangkatan cepat ----------
  function powIteratif(g, n) {
    let hasil = 1;
    let basis = g;
    while (n > 0) {
      if (n % 2 === 1) hasil *= basis;   // bit eksponen = 1: ikutkan basis
      n = Math.floor(n / 2);
      if (n > 0) basis *= basis;         // kuadratkan basis
    }
    return hasil;
  }
  function powIteratifHitung(g, n) {
    let hasil = 1, basis = g, ops = 0;
    while (n > 0) {
      if (n % 2 === 1) { hasil *= basis; ops++; }
      n = Math.floor(n / 2);
      if (n > 0) { basis *= basis; ops++; }
    }
    return { nilai: hasil, ops: ops };
  }

  // ---------- REKURSIF: perpangkatan biasa ----------
  // T(n) = T(n-1) + c  ->  Theta(n)
  function powRekursif(g, n) {
    if (n === 0) return 1;
    return g * powRekursif(g, n - 1);
  }
  function powRekursifHitung(g, n) {
    if (n === 0) return { nilai: 1, ops: 0 };
    const s = powRekursifHitung(g, n - 1);
    return { nilai: g * s.nilai, ops: s.ops + 1 };
  }

  // ---------- Mencari bulan mencapai target ----------
  // Periksa n = 1, 2, 3, ... sampai V0 * g^n >= target. Mengembalikan n (0 bila sudah tercapai, -1 bila lewat batas).
  function cariBulan(powFn, v0, target, g, batas) {
    batas = batas || 5000;
    if (v0 >= target) return 0;
    for (let n = 1; n <= batas; n++) {
      if (v0 * powFn(g, n) >= target) return n;
    }
    return -1;
  }
  function cariBulanHitung(powHitungFn, v0, target, g, batas) {
    batas = batas || 5000;
    if (v0 >= target) return { bulan: 0, ops: 0 };
    let ops = 0;
    for (let n = 1; n <= batas; n++) {
      const h = powHitungFn(g, n);
      ops += h.ops;
      if (v0 * h.nilai >= target) return { bulan: n, ops: ops };
    }
    return { bulan: -1, ops: ops };
  }

  // Rumus tertutup (pembanding): n* = ceil( ln(target/V0) / ln(1+r) )
  function bulanRumus(v0, target, r) {
    if (v0 >= target) return 0;
    return Math.ceil(Math.log(target / v0) / Math.log1p(r));
  }

  return {
    powIteratif: powIteratif, powIteratifHitung: powIteratifHitung,
    powRekursif: powRekursif, powRekursifHitung: powRekursifHitung,
    cariBulan: cariBulan, cariBulanHitung: cariBulanHitung, bulanRumus: bulanRumus
  };
});
