#include <iostream>
#include "mahasiswa.h"

int main () {
    mahsiswa data[] = {
        {"2026001", "budi", 3.75},
        {"2026002", "siti", 3.90},
    };

    int n = sizeof(data) / sizeof(data[0]);

    for (int i = 0; i < n; ++i) cetak(data[i]) ;

    std::cout << "rata - rata IPK: " << rataipk(data, n) << '\n';
    std::cout << "cari 2026002: indeks" << carinim(data, n, "2026002") << '\n';

    return 0;
}