#include <iostream>
#include <limits>
#include <string>
#include "mahasiswa.h"

int main() {
    int n = 0;
    std::cout << "Jumlah mahasiswa: ";
    while (!(std::cin >> n) || n <= 0) {
        std::cout << "Masukkan jumlah > 0: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Mahasiswa* data = new Mahasiswa[n];

    for (int i = 0; i < n; ++i) {
        std::cout << "\nMahasiswa ke-" << (i + 1) << '\n';
        std::cout << "NIM : ";
        std::getline(std::cin, data[i].nim);
        std::cout << "Nama: ";
        std::getline(std::cin, data[i].nama);
        std::cout << "IPK : ";
        while (!(std::cin >> data[i].ipk) || data[i].ipk < 0.0 || data[i].ipk > 4.0) {
            std::cout << "IPK harus 0.0 - 4.0. Masukkan ulang: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "\n--- Data Mahasiswa ---\n";
    for (int i = 0; i < n; ++i) {
        cetak(data[i]);
    }

    std::cout << "Rata-rata IPK: " << rataIpk(data, n) << '\n';

    urutIpk(data, n);
    std::cout << "\n--- Data Setelah Diurutkan IPK Tertinggi ---\n";
    for (int i = 0; i < n; ++i) {
        cetak(data[i]);
    }

    std::string target;
    std::cout << "\nCari NIM: ";
    std::getline(std::cin, target);
    int idx = cariNim(data, n, target);
    std::cout << "Cari " << target << ": indeks " << idx << '\n';

    delete[] data;
    return 0;
}
