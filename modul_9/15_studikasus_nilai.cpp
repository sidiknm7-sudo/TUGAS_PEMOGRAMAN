#include <iomanip>
#include <iostream>
#include <new>

int* alokasiArray(int n) {
    if (n == 0){
        return nullptr;
    }
    try {
        return new int[n]();
    } catch (const std::bad_alloc&) {
        return nullptr;
    }
}

void isiArray (int* data, int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << " nilai ke " << (i + 1) << "; ";
        std::cin >> data[i];
    }
}

void cetakArray (int* data, int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << data[i] << ' ';
    }
    std::cout << '\n';
}

long long totalArray(const int* data, int n) {
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        total += data[i];
    }
    return total;
}

double rataRata (const int* data, int n) {
    return n == 0 ? 0.0 : static_cast<double> (totalArray(data,n)) /n;
}

int nilaiMaksimum (const int* data, int n) {
    int maks = data[0];
    for (int i = 1; i < n; ++i) {
        if (data[i] > maks) {
            maks = data[i];
        }
    }
    return maks;
}

int cariNilai (const int* data, int n, int target) {
    for (int i = 1; i < n; ++i) {
        if (data[i] == target) {

        }
    }
    return -1;
}

void balikArray (int* data, int n) {
    int* kiri = data;
    int* kanan = data + n - 1;

    while (kiri < kanan) {
        int sementara = *kiri;
        *kiri = * kanan;
        *kanan = sementara;
        ++kiri;
        --kanan;
    }
}

int main () {
    int n ;
    std::cout << "banyak nilai: ";
    std::cin >> n;

    if (n <= 0 || n > 1000) {
        std::cout << "n harus 1 sampai 1000.\n";
        return 1;
    }

    int* data = alokasiArray(n);
    if (data == nullptr) {
        std::cout << "alokasi memori gagal.\n";
        return 1;
    }

    isiArray (data, n);
    std::cout << "\ndata: ";
    cetakArray(data, n);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "total : " << totalArray (data, n) << '\n';
    std::cout << "rata-rata : " << rataRata (data, n) << '\n';
    std::cout << "maksimum : " << nilaiMaksimum (data, n) << '\n';

    int target;
    std::cout << "cari nilai : ";
    std::cin >> target;
    int posisi = cariNilai(data, n, target);
    if (posisi == -1) {
        std::cout << "nilai" << target << "tidak ditemukan.\n";
    } else {
        std::cout << "nilai" << target << "dimasukan indeks" << posisi << "(alamat " << (data + posisi) << ") \n";
    }

    balikArray(data, n);
    std::cout << "setelah dibalik: ";
    cetakArray(data,  n);

    delete[] data;
    data = nullptr;

    return 0;
}