// dataset.hpp
// Membaca dataset Indonesia Tourism Destination (Kaggle, aprabowo).
//   tourism_with_id.csv : Place_Id, Place_Name, Description, Category, City, Price, Rating, ...
//   tourism_rating.csv  : User_Id, Place_Id, Place_Ratings
//
// Dataset tidak punya kolom "jumlah kunjungan", jadi V0 (jumlah kunjungan awal)
// diproksikan dengan banyaknya rating/ulasan per destinasi di tourism_rating.csv.
#pragma once

#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using Baris = std::vector<std::string>;

struct Destinasi {
    int id = 0;
    std::string nama, kota, kategori;
    double rating = 0.0;
    long long v0 = 1;  // proksi kunjungan awal = jumlah rating (minimal 1)
};

// Pembaca CSV sederhana yang menangani tanda kutip, koma dan baris baru di dalam kutip
// (kolom Description di dataset ini berisi koma).
inline std::vector<Baris> baca_csv(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Tidak bisa membuka file: " + path);
    std::string data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    if (data.size() >= 3 && static_cast<unsigned char>(data[0]) == 0xEF &&
        static_cast<unsigned char>(data[1]) == 0xBB && static_cast<unsigned char>(data[2]) == 0xBF)
        data.erase(0, 3);  // buang BOM UTF-8

    std::vector<Baris> rows;
    Baris row;
    std::string field;
    bool kutip = false;

    auto akhiri_baris = [&]() {
        row.push_back(field);
        field.clear();
        if (!(row.size() == 1 && row[0].empty())) rows.push_back(row);
        row.clear();
    };

    for (std::size_t i = 0; i < data.size(); ++i) {
        const char c = data[i];
        if (kutip) {
            if (c == '"') {
                if (i + 1 < data.size() && data[i + 1] == '"') {
                    field += '"';
                    ++i;
                } else {
                    kutip = false;
                }
            } else {
                field += c;
            }
        } else if (c == '"') {
            kutip = true;
        } else if (c == ',') {
            row.push_back(field);
            field.clear();
        } else if (c == '\n') {
            akhiri_baris();
        } else if (c != '\r') {
            field += c;
        }
    }
    if (!field.empty() || !row.empty()) akhiri_baris();
    return rows;
}

inline std::string pangkas(const std::string& s) {
    const char* spasi = " \t\r\n";
    const auto a = s.find_first_not_of(spasi);
    if (a == std::string::npos) return "";
    const auto b = s.find_last_not_of(spasi);
    return s.substr(a, b - a + 1);
}

inline int cari_kolom(const Baris& header, const std::string& nama, const std::string& file) {
    for (std::size_t i = 0; i < header.size(); ++i)
        if (pangkas(header[i]) == nama) return static_cast<int>(i);
    std::string daftar;
    for (const auto& h : header) daftar += "[" + pangkas(h) + "] ";
    throw std::runtime_error("Kolom '" + nama + "' tidak ada di " + file + ". Kolom yang ada: " + daftar);
}

inline std::vector<Destinasi> muat_dataset(const std::string& dir) {
    const std::string f_tempat = dir + "/tourism_with_id.csv";
    const std::string f_rating = dir + "/tourism_rating.csv";

    // 1) hitung jumlah rating per Place_Id
    std::unordered_map<int, long long> jumlah_rating;
    {
        const auto rows = baca_csv(f_rating);
        if (rows.empty()) throw std::runtime_error(f_rating + " kosong");
        const int c_id = cari_kolom(rows[0], "Place_Id", f_rating);
        for (std::size_t i = 1; i < rows.size(); ++i) {
            if (static_cast<int>(rows[i].size()) <= c_id) continue;
            try {
                ++jumlah_rating[std::stoi(pangkas(rows[i][c_id]))];
            } catch (...) {
            }
        }
    }

    // 2) baca daftar destinasi
    std::vector<Destinasi> hasil;
    const auto rows = baca_csv(f_tempat);
    if (rows.empty()) throw std::runtime_error(f_tempat + " kosong");
    const int c_id = cari_kolom(rows[0], "Place_Id", f_tempat);
    const int c_nama = cari_kolom(rows[0], "Place_Name", f_tempat);
    const int c_kat = cari_kolom(rows[0], "Category", f_tempat);
    const int c_kota = cari_kolom(rows[0], "City", f_tempat);
    const int c_rating = cari_kolom(rows[0], "Rating", f_tempat);
    const int terbesar = std::max(std::max(c_id, c_nama), std::max(std::max(c_kat, c_kota), c_rating));

    for (std::size_t i = 1; i < rows.size(); ++i) {
        if (static_cast<int>(rows[i].size()) <= terbesar) continue;
        Destinasi d;
        try {
            d.id = std::stoi(pangkas(rows[i][c_id]));
        } catch (...) {
            continue;
        }
        d.nama = pangkas(rows[i][c_nama]);
        d.kategori = pangkas(rows[i][c_kat]);
        d.kota = pangkas(rows[i][c_kota]);
        try {
            d.rating = std::stod(pangkas(rows[i][c_rating]));
        } catch (...) {
        }
        const auto it = jumlah_rating.find(d.id);
        d.v0 = (it == jumlah_rating.end() || it->second < 1) ? 1 : it->second;
        hasil.push_back(d);
    }
    return hasil;
}
