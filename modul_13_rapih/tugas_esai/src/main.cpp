#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include "mahasiswa.h"

int main() {
    int n = 0;
    std::cout << "Masukkan jumlah mahasiswa: ";
    while (!(std::cin >> n) || n <= 0) {
        std::cout << "Jumlah harus bilangan bulat positif. Coba lagi: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Mahasiswa* daftar = new Mahasiswa[n];

    for (int i = 0; i < n; ++i) {
        std::cout << "\nData Mahasiswa ke-" << (i + 1) << '\n';
        std::cout << "NIM  : ";
        std::getline(std::cin, daftar[i].nim);

        std::cout << "Nama : ";
        std::getline(std::cin, daftar[i].nama);

        std::cout << "IPK  : ";
        while (!(std::cin >> daftar[i].ipk) || daftar[i].ipk < 0.0 || daftar[i].ipk > 4.0) {
            std::cout << "IPK harus di antara 0.00 sampai 4.00. Masukkan ulang IPK: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "\n--- Daftar Mahasiswa Awal ---\n";
    tampilSemua(daftar, n);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Rata-rata IPK: " << hitungRataIpk(daftar, n) << '\n';

    urutkanIpk(daftar, n);
    std::cout << "\n--- Daftar Mahasiswa Setelah Diurutkan (IPK Tertinggi) ---\n";
    tampilSemua(daftar, n);

    std::string targetNim;
    std::cout << "\nMasukkan NIM yang dicari: ";
    std::getline(std::cin, targetNim);

    int idx = cariNim(daftar, n, targetNim);
    if (idx != -1) {
        std::cout << "Ditemukan pada indeks ke-" << idx << ": "
                  << daftar[idx].nim << " | "
                  << daftar[idx].nama << " | IPK: "
                  << daftar[idx].ipk << '\n';
    } else {
        std::cout << "Mahasiswa dengan NIM " << targetNim << " tidak ditemukan.\n";
    }

    delete[] daftar;
    return 0;
}
