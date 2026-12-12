#include <iomanip>
#include <iostream>
#include <new>
#include <string>

bool buatInventaris(int n, std::string*& kode, std::string*& nama, int*& stok, double*& harga) {
    if (n < 1 || n > 100) {
        return false;
    }
    try {
        kode = new std::string[n];
        nama = new std::string[n];
        stok = new int[n]();
        harga = new double[n]();
        return true;
    } catch (const std::bad_alloc&) {
        delete[] kode;
        delete[] nama;
        delete[] stok;
        delete[] harga;
        kode = nullptr;
        nama = nullptr;
        stok = nullptr;
        harga = nullptr;
        return false;
    }
}

void hapusInventaris(std::string*& kode, std::string*& nama, int*& stok, double*& harga) {
    delete[] kode;  kode = nullptr;
    delete[] nama;  nama = nullptr;
    delete[] stok;  stok = nullptr;
    delete[] harga; harga = nullptr;
}

int cariIndeks(const std::string* kode, int n, const std::string& target) {
    for (int i = 0; i < n; ++i) {
        if (kode[i] == target) return i;
    }
    return -1;
}

void inputData(std::string* kode, std::string* nama, int* stok, double* harga, int n) {
    for (int i = 0; i < n; ++i) {
        while (true) {
            std::cout << "Kode barang ke-" << (i + 1) << ": ";
            std::cin >> kode[i];
            if (!kode[i].empty() && cariIndeks(kode, i, kode[i]) == -1) break;
            std::cout << "Kode tidak boleh kosong atau sama.\n";
        }
        while (true) {
            std::cout << "Nama barang ke-" << (i + 1) << ": ";
            std::cin >> nama[i];
            if (!nama[i].empty()) break;
            std::cout << "Nama tidak boleh kosong.\n";
        }
        while (true) {
            std::cout << "Stok (0-1000000): ";
            if (std::cin >> stok[i] && stok[i] >= 0 && stok[i] <= 1000000) break;
            std::cout << "Stok tidak valid.\n";
        }
        while (true) {
            std::cout << "Harga (100-1000000000): ";
            if (std::cin >> harga[i] && harga[i] >= 100.0 && harga[i] <= 1000000000.0) break;
            std::cout << "Harga tidak valid.\n";
        }
    }
}

void tampilData(const std::string* kode, const std::string* nama,
                const int* stok, const double* harga, int n) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nKode | Nama | Stok | Harga\n";
    for (int i = 0; i < n; ++i) {
        std::cout << kode[i] << " | " << nama[i] << " | "
                  << stok[i] << " | Rp" << harga[i] << '\n';
    }
}

bool ubahStok(int* stok, int idx, int selisih) {
    long long baru = static_cast<long long>(stok[idx]) + selisih;
    if (baru < 0 || baru > 1000000) return false;
    stok[idx] = static_cast<int>(baru);
    return true;
}

double totalNilai(const int* stok, const double* harga, int n) {
    double total = 0.0;
    for (int i = 0; i < n; ++i) {
        total += static_cast<double>(stok[i]) * harga[i];
    }
    return total;
}

int main() {
    int n = 0;
    std::cout << "Jumlah jenis barang (1-100): ";
    if (!(std::cin >> n) || n < 1 || n > 100) {
        std::cout << "Jumlah barang tidak sah.\n";
        return 1;
    }

    std::string* kode = nullptr;
    std::string* nama = nullptr;
    int* stok = nullptr;
    double* harga = nullptr;

    if (!buatInventaris(n, kode, nama, stok, harga)) {
        std::cout << "Gagal alokasi memori.\n";
        return 1;
    }

    inputData(kode, nama, stok, harga, n);

    int menu = 0;
    while (menu != 5) {
        std::cout << "\n1. Tampil  2. Cari  3. Ubah Stok  4. Total Nilai  5. Keluar\nPilih: ";
        std::cin >> menu;

        if (menu == 1) {
            tampilData(kode, nama, stok, harga, n);
        } else if (menu == 2) {
            std::string cari;
            std::cout << "Kode dicari: ";
            std::cin >> cari;
            int idx = cariIndeks(kode, n, cari);
            if (idx == -1) {
                std::cout << "Barang tidak ditemukan.\n";
            } else {
                std::cout << "Ketemu: " << nama[idx] << ", stok " << stok[idx]
                          << ", harga Rp" << harga[idx] << '\n';
            }
        } else if (menu == 3) {
            std::string cari;
            int selisih = 0;
            std::cout << "Kode barang: ";
            std::cin >> cari;
            int idx = cariIndeks(kode, n, cari);
            if (idx == -1) {
                std::cout << "Barang tidak ditemukan.\n";
            } else {
                std::cout << "Perubahan stok (+/-): ";
                std::cin >> selisih;
                if (ubahStok(stok, idx, selisih)) {
                    std::cout << "Stok baru: " << stok[idx] << '\n';
                } else {
                    std::cout << "Stok tidak boleh negatif atau lebih dari 1.000.000.\n";
                }
            }
        } else if (menu == 4) {
            std::cout << std::fixed << std::setprecision(2);
            std::cout << "Total nilai inventaris: Rp" << totalNilai(stok, harga, n) << '\n';
        }
    }

    hapusInventaris(kode, nama, stok, harga);
    return 0;
}