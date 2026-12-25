// Tubes Analisis Kompleksitas Algoritma
// Perpangkatan Cepat (Fast Exponentiation) pada model pertumbuhan kunjungan wisata.
//
// Build :  make            (lihat README.md)
// Jalan :  ./build/tubes --data data
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "dataset.hpp"
#include "growth.hpp"
#include "power.hpp"

namespace fs = std::filesystem;
using u64 = std::uint64_t;

struct Opsi {
    std::string data = "data";
    std::string out = "results";
    double rate = 0.05;     // laju pertumbuhan per bulan (5%)
    double target = 1000;   // target jumlah kunjungan
    int top = 10;           // banyak baris yang ditampilkan di layar
    bool bench = true;
    bool bantuan = false;
};

static void cetak_bantuan() {
    std::printf(
        "Pemakaian: tubes [opsi]\n"
        "  --data DIR     folder berisi tourism_with_id.csv dan tourism_rating.csv (default: data)\n"
        "  --out DIR      folder hasil (default: results)\n"
        "  --rate R       laju pertumbuhan per bulan, mis. 0.05 = 5%% (default: 0.05)\n"
        "  --target N     target jumlah kunjungan (default: 1000)\n"
        "  --top K        tampilkan K destinasi tercepat dan terlama (default: 10)\n"
        "  --no-bench     lewati benchmark (hanya hitung untuk dataset)\n"
        "  --help         tampilkan bantuan ini\n"
        "Demo tanpa dataset asli:  tubes --data tests/sample\n");
}

static bool baca_opsi(int argc, char** argv, Opsi& o) {
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        auto nilai = [&](const char* nama) -> std::string {
            if (i + 1 >= argc) throw std::runtime_error(std::string("Opsi ") + nama + " butuh nilai");
            return argv[++i];
        };
        if (a == "--data") o.data = nilai("--data");
        else if (a == "--out") o.out = nilai("--out");
        else if (a == "--rate") o.rate = std::stod(nilai("--rate"));
        else if (a == "--target") o.target = std::stod(nilai("--target"));
        else if (a == "--top") o.top = std::stoi(nilai("--top"));
        else if (a == "--no-bench") o.bench = false;
        else if (a == "--help" || a == "-h") o.bantuan = true;
        else throw std::runtime_error("Opsi tidak dikenal: " + a);
    }
    return true;
}

// ---------- alat bantu ----------
static volatile double g_sink = 0.0;  // mencegah compiler membuang perhitungan yang diukur

template <typename F>
static double ukur_ns(F&& f) {  // rata-rata nanodetik per panggilan
    using clk = std::chrono::steady_clock;
    u64 reps = 1;
    for (;;) {
        const auto t0 = clk::now();
        for (u64 i = 0; i < reps; ++i) f();
        const auto t1 = clk::now();
        const double ns = std::chrono::duration<double, std::nano>(t1 - t0).count();
        if (ns >= 2e7 || reps >= (1ULL << 28)) return ns / static_cast<double>(reps);
        reps *= (ns < 1e5) ? 16 : 2;
    }
}

static std::string csv_esc(const std::string& s) {
    std::string r = "\"";
    for (char c : s) {
        if (c == '"') r += '"';
        r += c;
    }
    return r + "\"";
}

// ---------- 1) hitung untuk seluruh destinasi ----------
struct Baris1 {
    Destinasi d;
    HasilWaktu naif, cepat;
    long long rumus = 0;
};

static void proses_dataset(const Opsi& o) {
    const auto data = muat_dataset(o.data);
    if (data.empty()) throw std::runtime_error("Tidak ada destinasi yang terbaca dari " + o.data);

    std::vector<Baris1> hasil(data.size());
    for (std::size_t i = 0; i < data.size(); ++i) hasil[i].d = data[i];

    using clk = std::chrono::steady_clock;
    const auto a0 = clk::now();
    for (auto& b : hasil) b.naif = waktu_naif(static_cast<double>(b.d.v0), o.target, o.rate);
    const auto a1 = clk::now();
    for (auto& b : hasil) b.cepat = waktu_cepat(static_cast<double>(b.d.v0), o.target, o.rate);
    const auto a2 = clk::now();
    for (auto& b : hasil) b.rumus = waktu_rumus(static_cast<double>(b.d.v0), o.target, o.rate);

    const double us_naif = std::chrono::duration<double, std::micro>(a1 - a0).count();
    const double us_cepat = std::chrono::duration<double, std::micro>(a2 - a1).count();

    int sama_naif_cepat = 0, sama_rumus = 0;
    u64 op_naif = 0, op_cepat = 0;
    long long tmin = hasil[0].cepat.t, tmax = hasil[0].cepat.t, tsum = 0;
    for (const auto& b : hasil) {
        if (b.naif.t == b.cepat.t) ++sama_naif_cepat;
        if (b.rumus == b.cepat.t) ++sama_rumus;
        op_naif += b.naif.ops;
        op_cepat += b.cepat.ops;
        tmin = std::min(tmin, b.cepat.t);
        tmax = std::max(tmax, b.cepat.t);
        tsum += b.cepat.t;
    }

    std::printf("\n=== HASIL UNTUK DATASET ===\n");
    std::printf("Folder data     : %s\n", o.data.c_str());
    std::printf("Jumlah destinasi: %zu\n", hasil.size());
    std::printf("Model           : V(t) = V0 * (1 + %.4f)^t   (t dalam bulan)\n", o.rate);
    std::printf("Target kunjungan: %.0f   (V0 = jumlah rating per destinasi, proksi)\n\n", o.target);

    auto urut = hasil;
    std::sort(urut.begin(), urut.end(), [](const Baris1& x, const Baris1& y) {
        return x.cepat.t != y.cepat.t ? x.cepat.t < y.cepat.t : x.d.id < y.d.id;
    });
    auto cetak = [&](const Baris1& b) {
        std::printf("%-34.34s %-11.11s %6lld %8lld %8lld %8lld %9llu %9llu\n", b.d.nama.c_str(),
                    b.d.kota.c_str(), b.d.v0, b.naif.t, b.cepat.t, b.rumus,
                    static_cast<unsigned long long>(b.naif.ops),
                    static_cast<unsigned long long>(b.cepat.ops));
    };
    const char* judul = "Destinasi                          Kota               V0  t_naif t_cepat  t_rumus   op_naif  op_cepat\n";
    const int k = std::min<int>(o.top, static_cast<int>(urut.size()));
    std::printf("-- %d destinasi yang PALING CEPAT mencapai target --\n%s", k, judul);
    for (int i = 0; i < k; ++i) cetak(urut[i]);
    std::printf("\n-- %d destinasi yang PALING LAMA mencapai target --\n%s", k, judul);
    for (int i = 0; i < k; ++i) cetak(urut[urut.size() - 1 - i]);

    std::printf("\nRingkasan\n");
    std::printf("  t (bulan): min %lld, maks %lld, rata-rata %.1f\n", tmin, tmax,
                static_cast<double>(tsum) / static_cast<double>(hasil.size()));
    std::printf("  Verifikasi: naif == cepat pada %d/%zu destinasi; rumus == cepat pada %d/%zu\n",
                sama_naif_cepat, hasil.size(), sama_rumus, hasil.size());
    std::printf("  Total perkalian : naif %llu, cepat %llu\n", static_cast<unsigned long long>(op_naif),
                static_cast<unsigned long long>(op_cepat));
    std::printf("  Total waktu     : naif %.1f us, cepat %.1f us\n", us_naif, us_cepat);
    std::printf("  Catatan: untuk t sekecil ini keduanya sama-sama instan; perbedaan kompleksitas\n");
    std::printf("           baru terlihat jelas pada benchmark skala besar di bawah.\n");

    fs::create_directories(o.out);
    std::ofstream f(o.out + "/hasil_destinasi.csv");
    f << "Place_Id,Place_Name,City,Category,V0_jumlah_rating,Target,t_naif,t_cepat,t_rumus,op_naif,op_cepat\n";
    for (const auto& b : hasil)
        f << b.d.id << ',' << csv_esc(b.d.nama) << ',' << csv_esc(b.d.kota) << ',' << csv_esc(b.d.kategori)
          << ',' << b.d.v0 << ',' << o.target << ',' << b.naif.t << ',' << b.cepat.t << ',' << b.rumus << ','
          << b.naif.ops << ',' << b.cepat.ops << '\n';
    std::printf("  Disimpan: %s/hasil_destinasi.csv\n", o.out.c_str());
}

// ---------- 2) benchmark waktu mencapai target (skala besar) ----------
static void bench_waktu_target(const Opsi& o) {
    const double r = 1e-5;  // laju kecil supaya t menjadi sangat besar
    const double v0 = 1.0;
    const int eksponen[] = {1, 2, 3, 5, 8, 12, 20, 35, 60, 100, 150, 200, 300};  // target = 10^k * V0

    std::printf("\n=== BENCHMARK 1: waktu mencapai target (r = %.0e, V0 = 1) ===\n", r);
    std::printf("%-8s %12s %10s %10s %12s %10s %12s %12s\n", "target", "t_naif", "t_cepat", "t_rumus",
                "op_naif", "op_cepat", "ns_naif", "ns_cepat");

    std::ofstream f(o.out + "/benchmark_waktu_target.csv");
    f << "target_kali,t_naif,t_cepat,t_rumus,op_naif,op_cepat,ns_naif,ns_cepat\n";
    for (int k : eksponen) {
        const double target = std::pow(10.0, k);
        const HasilWaktu hn = waktu_naif(v0, target, r);
        const HasilWaktu hc = waktu_cepat(v0, target, r);
        const long long tr = waktu_rumus(v0, target, r);
        const double ns_n = ukur_ns([&] { g_sink = static_cast<double>(waktu_naif(v0, target, r).t); });
        const double ns_c = ukur_ns([&] { g_sink = static_cast<double>(waktu_cepat(v0, target, r).t); });
        std::printf("1e%-6d %12lld %10lld %10lld %12llu %10llu %12.0f %12.0f%s\n", k, hn.t, hc.t, tr,
                    static_cast<unsigned long long>(hn.ops), static_cast<unsigned long long>(hc.ops), ns_n,
                    ns_c, (hn.t == hc.t) ? "" : "  <-- BEDA");
        f << "1e" << k << ',' << hn.t << ',' << hc.t << ',' << tr << ',' << hn.ops << ',' << hc.ops << ','
          << ns_n << ',' << ns_c << '\n';
    }
    std::printf("  Disimpan: %s/benchmark_waktu_target.csv\n", o.out.c_str());
}

// ---------- 3) benchmark perpangkatan murni (modular) ----------
static void bench_pangkat_modular(const Opsi& o) {
    const u64 base = 123456789ULL;
    const u64 ns[] = {10ULL,      50ULL,      100ULL,      500ULL,       1000ULL,     5000ULL,    10000ULL,
                      50000ULL,   100000ULL,  500000ULL,   1000000ULL,   5000000ULL,  10000000ULL,
                      50000000ULL, 100000000ULL};

    std::printf("\n=== BENCHMARK 2: base^n mod (10^9+7), eksponen n besar ===\n");
    std::printf("%-12s %12s %10s %14s %12s %s\n", "n", "op_naif", "op_cepat", "ns_naif", "ns_cepat", "hasil");

    std::ofstream f(o.out + "/benchmark_pangkat_modular.csv");
    f << "n,op_naif,op_cepat,ns_naif,ns_cepat,hasil_sama\n";
    for (u64 n : ns) {
        u64 op_n = 0, op_c = 0;
        const u64 rn = power_naive<u64>(base, n, 1ULL, mulmod, op_n);
        const u64 rc = power_fast<u64>(base, n, 1ULL, mulmod, op_c);
        const double ns_n = ukur_ns([&] {
            u64 ops = 0;
            g_sink = static_cast<double>(power_naive<u64>(base, n, 1ULL, mulmod, ops));
        });
        const double ns_c = ukur_ns([&] {
            u64 ops = 0;
            g_sink = static_cast<double>(power_fast<u64>(base, n, 1ULL, mulmod, ops));
        });
        std::printf("%-12llu %12llu %10llu %14.0f %12.0f %s\n", static_cast<unsigned long long>(n),
                    static_cast<unsigned long long>(op_n), static_cast<unsigned long long>(op_c), ns_n, ns_c,
                    rn == rc ? "sama" : "BEDA!");
        f << n << ',' << op_n << ',' << op_c << ',' << ns_n << ',' << ns_c << ',' << (rn == rc ? 1 : 0) << '\n';
    }
    std::printf("  Disimpan: %s/benchmark_pangkat_modular.csv\n", o.out.c_str());
}

int main(int argc, char** argv) {
    try {
        Opsi o;
        baca_opsi(argc, argv, o);
        if (o.bantuan) {
            cetak_bantuan();
            return 0;
        }
        if (!(o.rate > 1e-9 && o.rate < 10.0)) throw std::runtime_error("--rate harus di antara 1e-9 dan 10");
        if (!(o.target > 0)) throw std::runtime_error("--target harus positif");

        if (!fs::exists(o.data + "/tourism_with_id.csv") || !fs::exists(o.data + "/tourism_rating.csv")) {
            std::fprintf(stderr,
                         "File dataset tidak ditemukan di folder '%s'.\n"
                         "Unduh dari kaggle.com/datasets/aprabowo/indonesia-tourism-destination lalu taruh\n"
                         "tourism_with_id.csv dan tourism_rating.csv di folder tersebut.\n"
                         "Untuk mencoba dulu pakai data contoh:  tubes --data tests/sample\n",
                         o.data.c_str());
            return 1;
        }

        fs::create_directories(o.out);
        proses_dataset(o);
        if (o.bench) {
            bench_waktu_target(o);
            bench_pangkat_modular(o);
        }
        std::printf("\nSelesai. Buat grafik dengan:  python3 scripts/plot.py\n");
        return 0;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "Error: %s\n", e.what());
        return 1;
    }
}
