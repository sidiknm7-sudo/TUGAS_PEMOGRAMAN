#include "mahasiswa.h"
#include <iomanip>
#include <iostream>

void tampilSemua(const Mahasiswa* data, int n) {
    if (n <= 0) {
        std::cout << "Data mahasiswa kosong.\n";
        return;
    }

    std::cout << "==========================================\n";
    std::cout << std::left << std::setw(14) << "NIM"
              << std::setw(22) << "Nama"
              << std::right << std::setw(6) << "IPK" << '\n';
    std::cout << "==========================================\n";

    std::cout << std::fixed << std::setprecision(2);
    for (int i = 0; i < n; ++i) {
        std::cout << std::left << std::setw(14) << data[i].nim
                  << std::setw(22) << data[i].nama
                  << std::right << std::setw(6) << data[i].ipk << '\n';
    }
    std::cout << "==========================================\n";
}

double hitungRataIpk(const Mahasiswa* data, int n) {
    if (n <= 0) {
        return 0.0;
    }
    double total = 0.0;
    for (int i = 0; i < n; ++i) {
        total += data[i].ipk;
    }
    return total / n;
}

void urutkanIpk(Mahasiswa* data, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int maks = i;
        for (int j = i + 1; j < n; ++j) {
            if (data[j].ipk > data[maks].ipk) {
                maks = j;
            }
        }
        if (maks != i) {
            Mahasiswa sementara = data[i];
            data[i] = data[maks];
            data[maks] = sementara;
        }
    }
}

int cariNim(const Mahasiswa* data, int n, const std::string& nim) {
    for (int i = 0; i < n; ++i) {
        if (data[i].nim == nim) {
            return i;
        }
    }
    return -1;
}
