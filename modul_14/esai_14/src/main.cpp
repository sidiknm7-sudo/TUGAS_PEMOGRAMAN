#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include "mahasiswa.h"

int main() {
    int n = 0;
    std::cout << "Masukkan jumlah mahasiswa: ";
    while (!(std::cin >> n) || n <= 0) {
        std::cout << "Masukkan bilangan bulat positif (> 0): ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Mahasiswa* daftar = new Mahasiswa[n];

    bacaDataMahasiswa(daftar, n);

    std::cout << "\n=== Daftar Mahasiswa ===\n";
    tampilkanData(daftar, n);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Rata-rata IPK: " << hitungRataRataIpk(daftar, n) << '\n';

    urutkanBerdasarkanIpk(daftar, n);
    std::cout << "\n=== Daftar Mahasiswa Diurutkan (IPK Tertinggi) ===\n";
    tampilkanData(daftar, n);

    std::string nimCari;
    std::cout << "\nMasukkan NIM yang ingin dicari: ";
    std::getline(std::cin, nimCari);

    int posisi = cariIndeksByNim(daftar, n, nimCari);
    if (posisi != -1) {
        std::cout << "Data ditemukan pada indeks [" << posisi << "]: "
                  << daftar[posisi].nim << " | "
                  << daftar[posisi].nama << " | IPK: "
                  << daftar[posisi].ipk << '\n';
    } else {
        std::cout << "NIM '" << nimCari << "' tidak ditemukan.\n";
    }

    delete[] daftar;
    return 0;
}
