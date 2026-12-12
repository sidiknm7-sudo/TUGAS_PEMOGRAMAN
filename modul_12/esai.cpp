#include <cctype>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

const int MAKS_KONTAK = 1000;
const std::string BERKAS_DATA = "kontak.txt";
const std::string BERKAS_TMP = "kontak.tmp";

struct Kontak {
    std::string nama;
    std::string telepon;
    std::string email;
};

std::string trim(const std::string& s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == std::string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

std::string keLower(const std::string& s) {
    std::string res = s;
    for (char& c : res) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return res;
}

bool fieldValid(const std::string& s) {
    return !s.empty() && (s.find('|') == std::string::npos);
}

int muatData(Kontak data[], int maks, const std::string& berkas) {
    std::ifstream in(berkas);
    if (!in.is_open()) return 0;

    int n = 0, barisKe = 0;
    std::string baris;

    while (std::getline(in, baris)) {
        ++barisKe;
        if (trim(baris).empty()) continue;
        if (n >= maks) break;

        std::istringstream ss(baris);
        std::string nama, telp, email;

        if (std::getline(ss, nama, '|') &&
            std::getline(ss, telp, '|') &&
            std::getline(ss, email)) {
            if (email.find('|') != std::string::npos) continue;
            nama = trim(nama);
            telp = trim(telp);
            email = trim(email);
            if (fieldValid(nama) && fieldValid(telp) && fieldValid(email)) {
                data[n++] = {nama, telp, email};
            }
        }
    }

    in.close();
    return n;
}

bool simpanData(const Kontak data[], int n, const std::string& berkas) {
    std::ofstream out(BERKAS_TMP, std::ios::out | std::ios::trunc);
    if (!out.is_open()) return false;

    for (int i = 0; i < n; ++i) {
        out << data[i].nama << '|' << data[i].telepon << '|' << data[i].email << '\n';
    }

    if (out.fail()) {
        out.close();
        std::remove(BERKAS_TMP.c_str());
        return false;
    }

    out.close();
    std::remove(berkas.c_str());
    return std::rename(BERKAS_TMP.c_str(), berkas.c_str()) == 0;
}

void tampilKontak(const Kontak data[], int n) {
    if (n == 0) {
        std::cout << "Belum ada kontak.\n";
        return;
    }

    std::cout << std::left << std::setw(4) << "No"
              << std::setw(24) << "Nama"
              << std::setw(16) << "Telepon"
              << std::setw(28) << "Email" << '\n';
    for (int i = 0; i < n; ++i) {
        std::cout << std::left << std::setw(4) << (i + 1)
                  << std::setw(24) << data[i].nama
                  << std::setw(16) << data[i].telepon
                  << std::setw(28) << data[i].email << '\n';
    }
}

void tambahKontak(Kontak data[], int& n, int maks) {
    if (n >= maks) return;
    Kontak k;

    do {
        std::cout << "Nama   : ";
        std::getline(std::cin, k.nama);
        k.nama = trim(k.nama);
    } while (!fieldValid(k.nama));

    do {
        std::cout << "Telepon: ";
        std::getline(std::cin, k.telepon);
        k.telepon = trim(k.telepon);
    } while (!fieldValid(k.telepon));

    do {
        std::cout << "Email  : ";
        std::getline(std::cin, k.email);
        k.email = trim(k.email);
    } while (!fieldValid(k.email));

    data[n++] = k;
    simpanData(data, n, BERKAS_DATA);
}

void cariKontak(const Kontak data[], int n) {
    std::string kunci;
    std::cout << "Cari nama: ";
    std::getline(std::cin, kunci);
    kunci = keLower(trim(kunci));
    if (kunci.empty()) return;

    for (int i = 0; i < n; ++i) {
        if (keLower(data[i].nama).find(kunci) != std::string::npos) {
            std::cout << data[i].nama << " | " << data[i].telepon << " | " << data[i].email << '\n';
        }
    }
}

void hapusKontak(Kontak data[], int& n) {
    std::string target;
    std::cout << "Nama persis yang dihapus: ";
    std::getline(std::cin, target);
    target = trim(target);

    int idx = -1;
    for (int i = 0; i < n; ++i) {
        if (data[i].nama == target) {
            idx = i;
            break;
        }
    }
    if (idx == -1) return;

    for (int i = idx; i < n - 1; ++i) {
        data[i] = data[i + 1];
    }
    --n;
    simpanData(data, n, BERKAS_DATA);
}

int main() {
    Kontak daftar[MAKS_KONTAK];
    int jumlah = muatData(daftar, MAKS_KONTAK, BERKAS_DATA);

    while (true) {
        std::cout << "\n1. Tampil\n2. Tambah\n3. Cari\n4. Hapus\n5. Keluar\nPilih: ";
        std::string input;
        std::getline(std::cin, input);
        int menu = 0;
        try {
            menu = std::stoi(trim(input));
        } catch (...) {
            menu = -1;
        }

        switch (menu) {
            case 1: tampilKontak(daftar, jumlah); break;
            case 2: tambahKontak(daftar, jumlah, MAKS_KONTAK); break;
            case 3: cariKontak(daftar, jumlah); break;
            case 4: hapusKontak(daftar, jumlah); break;
            case 5: return 0;
            default: std::cout << "Pilihan tidak valid.\n"; break;
        }
    }
}