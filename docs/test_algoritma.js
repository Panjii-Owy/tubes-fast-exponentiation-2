// Uji kebenaran:  node docs/test_algoritma.js
const A = require("./algoritma.js");
let gagal = 0;
function cek(k, p) { if (!k) { console.log("GAGAL:", p); gagal++; } }
function relEq(a, b) { return Math.abs(a - b) <= 1e-9 * Math.max(1, Math.abs(a), Math.abs(b)); }
function popcount(n) { let c = 0; while (n > 0) { c += n % 2; n = Math.floor(n / 2); } return c; }

// 1) kasus pasti
cek(A.powIteratif(2, 10) === 1024 && A.powRekursif(2, 10) === 1024, "2^10");
cek(A.powIteratif(7, 0) === 1 && A.powRekursif(7, 0) === 1, "pangkat 0");
cek(A.powIteratif(3, 1) === 3 && A.powRekursif(3, 1) === 3, "pangkat 1");
cek(A.powIteratif(1.05, 13) > 1.88 && A.powIteratif(1.05, 13) < 1.89, "1,05^13 sekitar 1,886");

// 2) iteratif (cepat) == rekursif (biasa) dan jumlah perkalian sesuai teori
for (let n = 0; n <= 3000; n++) {
  const g = 1.001 + (n % 97) / 1000;
  const it = A.powIteratifHitung(g, n), re = A.powRekursifHitung(g, n);
  cek(relEq(it.nilai, re.nilai), "nilai sama n=" + n);
  cek(re.ops === n, "ops rekursif = n, n=" + n);
  if (n >= 1) cek(it.ops === popcount(n) + Math.floor(Math.log2(n)), "ops iteratif = popcount + floor(log2 n), n=" + n);
  cek(relEq(A.powIteratif(g, n), it.nilai) && relEq(A.powRekursif(g, n), re.nilai), "versi biasa = versi hitung, n=" + n);
}
cek(A.powIteratifHitung(1.05, 13).ops === 6, "n=13 -> 6 perkalian (iteratif)");
cek(A.powRekursifHitung(1.05, 13).ops === 13, "n=13 -> 13 perkalian (rekursif)");

// 3) mencari bulan: kedua algoritma sama dan dekat rumus tertutup
let s = 12345; const rnd = () => (s = (s * 1664525 + 1013904223) % 4294967296) / 4294967296;
for (let i = 0; i < 1500; i++) {
  const v0 = 12 + Math.floor(rnd() * 28), target = v0 * (1.01 + rnd() * 100000), r = 0.01 + rnd() * 0.2;
  const g = 1 + r;
  const bi = A.cariBulan(A.powIteratif, v0, target, g);
  const br = A.cariBulan(A.powRekursif, v0, target, g);
  const hi = A.cariBulanHitung(A.powIteratifHitung, v0, target, g);
  const hr = A.cariBulanHitung(A.powRekursifHitung, v0, target, g);
  cek(bi === br && hi.bulan === bi && hr.bulan === br, "cariBulan sama");
  cek(Math.abs(bi - A.bulanRumus(v0, target, r)) <= 1, "dekat rumus tertutup");
  cek(hr.ops === (bi * (bi + 1)) / 2, "ops rekursif = n(n+1)/2");
  cek(hi.ops < hr.ops || bi <= 2, "iteratif lebih sedikit perkalian untuk n besar");
}
// 4) kasus tepi dan batas aplikasi (r >= 1%, target <= 1e15, V0 >= 12)
cek(A.cariBulan(A.powRekursif, 10, 5, 1.1) === 0, "V0 >= target");
cek(A.cariBulan(A.powIteratif, 1, 1024, 2) === 10, "1 -> 1024 dengan r=100%");
const terberat = A.cariBulan(A.powRekursif, 12, 1e15, 1.01);
cek(terberat > 3000 && terberat < 3300 && terberat === A.cariBulan(A.powIteratif, 12, 1e15, 1.01), "kasus terberat (r=1%, 1e15), rekursi tidak overflow");
// contoh aplikasi: V0=28, r=5%, target 100 -> 27 bulan; target 1000 -> 74 bulan
cek(A.cariBulan(A.powIteratif, 28, 100, 1.05) === 27 && A.cariBulan(A.powRekursif, 28, 100, 1.05) === 27, "28 -> 100 = 27 bulan");
cek(A.cariBulan(A.powIteratif, 28, 1000, 1.05) === 74, "28 -> 1000 = 74 bulan");

console.log(gagal === 0 ? "SEMUA UJI LULUS" : gagal + " uji gagal");
process.exit(gagal === 0 ? 0 : 1);
