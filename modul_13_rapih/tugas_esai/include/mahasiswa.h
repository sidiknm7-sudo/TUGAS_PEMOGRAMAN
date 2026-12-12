#ifndef MAHASISWA_H
#define MAHASISWA_H

#include <string>

struct Mahasiswa {
    std::string nim;
    std::string nama;
    double ipk;
};

void tampilSemua(const Mahasiswa* data, int n);
double hitungRataIpk(const Mahasiswa* data, int n);
void urutkanIpk(Mahasiswa* data, int n);
int cariNim(const Mahasiswa* data, int n, const std::string& nim);

#endif
