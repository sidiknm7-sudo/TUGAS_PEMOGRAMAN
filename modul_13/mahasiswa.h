#ifndef MAHASISWA_H
#define MAHASISWA
#include <string>

struct mahsiswa {
    std::string nim;
    std::string nama;
    double ipk;
};

void cetak(const mahsiswa& m);
double rataipk(const mahsiswa* data, int n);
int carinim(const mahsiswa* data, int n, const std::string& nim);

#endif