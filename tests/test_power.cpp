// Uji kebenaran: jalankan dengan `make test`
#include <cmath>
#include <cstdio>
#include <random>

#include "../src/growth.hpp"
#include "../src/power.hpp"

static int gagal = 0;
#define CEK(kond, pesan)                                   \
    do {                                                   \
        if (!(kond)) {                                     \
            std::printf("GAGAL: %s\n", pesan);             \
            ++gagal;                                       \
        }                                                  \
    } while (0)

int main() {
    std::mt19937_64 rng(12345);

    // 1) kasus pasti
    std::uint64_t ops = 0;
    CEK(power_fast<std::uint64_t>(2, 10, 1, mulmod, ops) == 1024, "2^10 = 1024");
    CEK(power_fast<std::uint64_t>(7, 0, 1, mulmod, ops) == 1, "7^0 = 1");
    CEK(power_naive<std::uint64_t>(3, 0, 1, mulmod, ops) == 1, "3^0 = 1 (naif)");

    // 2) naif == cepat (modular) dan batas jumlah perkalian cepat <= 2*floor(log2 n) + 1
    for (int i = 0; i < 20000; ++i) {
        const std::uint64_t b = rng() % MOD, n = rng() % 5000;
        std::uint64_t on = 0, oc = 0;
        const auto rn = power_naive<std::uint64_t>(b, n, 1, mulmod, on);
        const auto rc = power_fast<std::uint64_t>(b, n, 1, mulmod, oc);
        CEK(rn == rc, "naif == cepat (modular)");
        if (n >= 1) {
            const int lg = 63 - __builtin_clzll(n);
            CEK(oc <= static_cast<std::uint64_t>(2 * lg + 1), "jumlah perkalian cepat <= 2*floor(log2 n)+1");
        }
        CEK(on == n, "jumlah perkalian naif == n");
    }

    // 3) waktu mencapai target: naif == cepat dan memenuhi definisi (t minimal)
    std::uniform_real_distribution<double> ur(0.0, 1.0);
    for (int i = 0; i < 20000; ++i) {
        const double v0 = 1.0 + std::floor(ur(rng) * 500);
        const double target = v0 * (1.0 + ur(rng) * 5000);
        const double r = 0.001 + ur(rng) * 0.2;
        const auto hn = waktu_naif(v0, target, r);
        const auto hc = waktu_cepat(v0, target, r);
        CEK(hn.t == hc.t, "waktu_naif == waktu_cepat");
        std::uint64_t o = 0;
        const double g = 1.0 + r;
        const double at = v0 * power_fast<double>(g, static_cast<std::uint64_t>(hc.t), 1.0, muldouble, o);
        const double sebelum =
            v0 * power_fast<double>(g, static_cast<std::uint64_t>(hc.t - 1), 1.0, muldouble, o);
        CEK(at >= target * (1 - 1e-12), "V(t) >= target");
        CEK(sebelum < target * (1 + 1e-12), "V(t-1) < target (t minimal)");
        CEK(std::llabs(waktu_rumus(v0, target, r) - hc.t) <= 1, "rumus tertutup dekat (selisih <= 1)");
    }

    // 4) kasus tepi
    CEK(waktu_cepat(10, 5, 0.1).t == 0 && waktu_naif(10, 5, 0.1).t == 0, "V0 >= target -> t = 0");
    CEK(waktu_cepat(1, 2, 1.0).t == 1, "V0=1, r=100%, target=2 -> t = 1");
    CEK(waktu_cepat(1, 1024, 1.0).t == 10, "V0=1, r=100%, target=1024 -> t = 10");

    if (gagal == 0) std::printf("SEMUA UJI LULUS\n");
    else std::printf("%d uji gagal\n", gagal);
    return gagal == 0 ? 0 : 1;
}
