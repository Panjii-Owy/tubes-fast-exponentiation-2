// power.hpp
// Dua cara menghitung base^n:
//   1. power_naive : kalikan base sebanyak n kali           -> O(n)
//   2. power_fast  : perpangkatan cepat (square-and-multiply) -> O(log n)
//
// Kedua fungsi menghitung jumlah perkalian yang dilakukan (parameter `ops`)
// supaya kompleksitasnya bisa dibuktikan secara empiris, bukan hanya lewat waktu.
#pragma once

#include <cstdint>

template <typename T, typename Mul>
T power_naive(T base, std::uint64_t n, T identity, Mul mul, std::uint64_t& ops) {
    T result = identity;
    for (std::uint64_t i = 0; i < n; ++i) {
        result = mul(result, base);
        ++ops;
    }
    return result;
}

// Invarian loop: result * base^n = (base_awal)^(n_awal)
// Tiap iterasi n dibagi dua, jadi iterasi paling banyak floor(log2 n) + 1.
template <typename T, typename Mul>
T power_fast(T base, std::uint64_t n, T identity, Mul mul, std::uint64_t& ops) {
    T result = identity;
    while (n > 0) {
        if (n & 1ULL) {
            result = mul(result, base);
            ++ops;
        }
        n >>= 1;
        if (n > 0) {
            base = mul(base, base);
            ++ops;
        }
    }
    return result;
}

// Perkalian modular dipakai untuk benchmark eksponen besar tanpa overflow.
constexpr std::uint64_t MOD = 1000000007ULL;
inline std::uint64_t mulmod(std::uint64_t a, std::uint64_t b) { return (a * b) % MOD; }
inline double muldouble(double a, double b) { return a * b; }
