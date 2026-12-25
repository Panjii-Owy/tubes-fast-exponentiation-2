// growth.hpp
// Model pertumbuhan eksponensial:  V(t) = V0 * (1 + r)^t
// Pertanyaan: berapa periode (bulan) t terkecil sehingga V(t) >= target ?
//
// Tiga cara menjawabnya:
//   waktu_naif  : kalikan satu per satu                     -> O(t)
//   waktu_cepat : kuadratkan berulang + susun t bit demi bit -> O(log t)
//   waktu_rumus : rumus tertutup ceil(ln(target/V0)/ln(1+r)) -> O(1), dipakai sebagai pembanding
#pragma once

#include <cmath>
#include <cstdint>
#include <vector>

struct HasilWaktu {
    long long t = 0;        // jumlah periode sampai V >= target
    std::uint64_t ops = 0;  // jumlah perkalian yang dipakai
    bool selesai = true;    // false jika cara naif berhenti karena kena batas iterasi
};

// Cara naif: V <- V * (1+r) diulang sampai V >= target.  Waktu O(t).
inline HasilWaktu waktu_naif(double v0, double target, double r,
                             std::uint64_t batas = 500000000ULL) {
    HasilWaktu h;
    const double g = 1.0 + r;
    double v = v0;
    while (v < target) {
        if (h.ops >= batas) {
            h.selesai = false;
            return h;
        }
        v *= g;
        ++h.t;
        ++h.ops;
    }
    return h;
}

// Cara cepat. Misal rasio = target / V0, g = 1 + r. Kita cari t terkecil dengan g^t >= rasio.
//   Tahap 1 (kuadratkan berulang): pw[k] = g^(2^k) sampai pw[K] >= rasio.
//            Ini K kali perkalian.
//   Tahap 2 (susun t bit demi bit): dari bit K-1 turun ke 0, pasang bit k
//            jika g^(t sementara) * pw[k] masih < rasio. Ini K kali perkalian.
//   Hasilnya t_maks dengan g^t_maks < rasio, jadi jawabannya t_maks + 1.
//   Total perkalian sekitar 2K = O(log t).
inline HasilWaktu waktu_cepat(double v0, double target, double r) {
    HasilWaktu h;
    if (v0 >= target) return h;  // sudah mencapai target di t = 0

    const double rasio = target / v0;
    std::vector<double> pw;  // pw[k] = (1+r)^(2^k)
    pw.push_back(1.0 + r);
    while (pw.back() < rasio) {
        const double p = pw.back();
        pw.push_back(p * p);
        ++h.ops;
    }
    const int K = static_cast<int>(pw.size()) - 1;  // pw[K] >= rasio, pw[K-1] < rasio

    double cur = 1.0;  // = g^t sementara
    long long t = 0;
    for (int k = K - 1; k >= 0; --k) {
        ++h.ops;
        const double next = cur * pw[k];
        if (next < rasio) {
            cur = next;
            t += 1LL << k;
        }
    }
    h.t = t + 1;
    return h;
}

// Rumus tertutup (pembanding / validasi).
inline long long waktu_rumus(double v0, double target, double r) {
    if (v0 >= target) return 0;
    return static_cast<long long>(std::ceil(std::log(target / v0) / std::log1p(r)));
}
