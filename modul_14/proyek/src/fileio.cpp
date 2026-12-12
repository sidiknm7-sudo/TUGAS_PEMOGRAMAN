#include "fileio.h"
#include <fstream>
#include <sstream>

bool muat(Database& db, const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        return false;
    }

    std::string baris;
    while (std::getline(in, baris)) {
        if (baris.empty()) {
            continue;
        }
        std::istringstream ss(baris);
        std::string nim, nama, ipkStr;
        if (!std::getline(ss, nim, '|') ||
            !std::getline(ss, nama, '|') ||
            !std::getline(ss, ipkStr)) {
            continue;
        }
        if (nim.empty() || nama.empty() || ipkStr.empty()) {
            continue;
        }
        try {
            double ipk = std::stod(ipkStr);
            if (ipk < 0.0 || ipk > 4.0) {
                continue;
            }
            if (cari(db, nim) != -1) {
                continue;
            }
            Mahasiswa m{nim, nama, ipk};
            tambah(db, m);
        } catch (const std::exception&) {
            // Lewati baris rusak
        }
    }
    return true;
}

bool simpan(const Database& db, const std::string& path) {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }
    for (int i = 0; i < db.jumlah; ++i) {
        out << db.items[i].nim << '|'
            << db.items[i].nama << '|'
            << db.items[i].ipk << '\n';
    }
    return true;
}
