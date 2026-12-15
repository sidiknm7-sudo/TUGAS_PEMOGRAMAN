#ifndef BUKU_H
#define BUKU_H

#include <string>

struct Buku {
    std::string kode;
    std::string judul;
    std::string penulis;
    int tahun;
    int stok;
};

struct Database {
    Buku* items;
    int jumlah;
    int kapasitas;
};

void inisialisasi(Database& db, int kapasitas);
void bebaskan(Database& db);

bool tambah(Database& db, const Buku& b);
int cariKode(const Database& db, const std::string& kode);

bool ubah(Database& db,
          const std::string& kode,
          const Buku& baru);

bool hapus(Database& db,
           const std::string& kode);

bool pinjam(Database& db,
            const std::string& kode);

bool kembali(Database& db,
             const std::string& kode);

void urutJudul(Database& db);
void urutTahun(Database& db);

int totalStok(const Database& db);

#endif