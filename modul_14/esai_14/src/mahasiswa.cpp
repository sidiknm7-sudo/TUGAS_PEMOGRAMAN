#include "mahasiswa.h"
#include <iomanip>
#include <iostream>
#include <limits>

void bacaDataMahasiswa(Mahasiswa* data, int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << "\n--- Mahasiswa ke-" << (i + 1) << " ---\n";
        while (true) {
            std::cout << "NIM  : ";
            std::getline(std::cin, data[i].nim);
            if (!data[i].nim.empty()) {
                break;
            }
            std::cout << "NIM tidak boleh kosong.\n";
        }

        while (true) {
            std::cout << "Nama : ";
            std::getline(std::cin, data[i].nama);
            if (!data[i].nama.empty()) {
                break;
            }
            std::cout << "Nama tidak boleh kosong.\n";
        }

        while (true) {
            std::cout << "IPK (0.00 - 4.00): ";
            if (std::cin >> data[i].ipk && data[i].ipk >= 0.0 && data[i].ipk <= 4.0) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
            std::cout << "IPK harus berupa angka antara 0.00 sampai 4.00.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

void tampilkanData(const Mahasiswa* data, int n) {
    if (n <= 0) {
        std::cout << "Tidak ada data mahasiswa.\n";
        return;
    }

    std::cout << "==============================================\n";
    std::cout << std::left << std::setw(14) << "NIM"
              << std::setw(24) << "Nama"
              << std::right << std::setw(8) << "IPK" << '\n';
    std::cout << "==============================================\n";

    std::cout << std::fixed << std::setprecision(2);
    for (int i = 0; i < n; ++i) {
        std::cout << std::left << std::setw(14) << data[i].nim
                  << std::setw(24) << data[i].nama
                  << std::right << std::setw(8) << data[i].ipk << '\n';
    }
    std::cout << "==============================================\n";
}

double hitungRataRataIpk(const Mahasiswa* data, int n) {
    if (n <= 0) {
        return 0.0;
    }
    double jumlah = 0.0;
    for (int i = 0; i < n; ++i) {
        jumlah += data[i].ipk;
    }
    return jumlah / n;
}

void urutkanBerdasarkanIpk(Mahasiswa* data, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int indeksTerbaik = i;
        for (int j = i + 1; j < n; ++j) {
            if (data[j].ipk > data[indeksTerbaik].ipk) {
                indeksTerbaik = j;
            }
        }
        if (indeksTerbaik != i) {
            Mahasiswa temp = data[i];
            data[i] = data[indeksTerbaik];
            data[indeksTerbaik] = temp;
        }
    }
}

int cariIndeksByNim(const Mahasiswa* data, int n, const std::string& nim) {
    for (int i = 0; i < n; ++i) {
        if (data[i].nim == nim) {
            return i;
        }
    }
    return -1;
}
