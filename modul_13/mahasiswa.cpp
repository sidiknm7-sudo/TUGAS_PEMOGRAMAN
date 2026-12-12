#include "mahasiswa.h"
#include <iostream>

void cetak(const mahsiswa& m){
    std::cout << m.nim << " | " << m.nama << " | " << m.ipk << '\n';
}

double rataipk(const mahsiswa* data, int n) {
    double total = 0.0;
    for (int i = 0; i < n; ++i) total += data[i].ipk;
    return n == 0 ? 0.0 : total / n;
}

int carinim(const mahsiswa* data, int n, const std::string& nim) {
    for (int i = 0; i < n; ++i) {
        if (data[i].nim == nim) return i;
    }
    return -1;
}