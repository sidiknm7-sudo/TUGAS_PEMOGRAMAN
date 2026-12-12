#ifndef MAHASISWA_H
#define MAHASISWA_H

#include <string>

struct Mahasiswa {
    std::string nim;
    std::string nama;
    double ipk;
};

void bacaDataMahasiswa(Mahasiswa* data, int n);
void tampilkanData(const Mahasiswa* data, int n);
double hitungRataRataIpk(const Mahasiswa* data, int n);
void urutkanBerdasarkanIpk(Mahasiswa* data, int n);
int cariIndeksByNim(const Mahasiswa* data, int n, const std::string& nim);

#endif
