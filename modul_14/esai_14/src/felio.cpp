#include "felio.h"

#include <fstream>
#include <sstream>

bool muat(Database& db, const std::string& path)
{
    std::ifstream in(path);

    if (!in.is_open())
    {
        return false;
    }

    std::string baris;

    while (std::getline(in, baris))
    {
        std::istringstream ss(baris);

        std::string kode;
        std::string judul;
        std::string penulis;
        std::string tahun;
        std::string stok;

        std::getline(ss, kode, '|');
        std::getline(ss, judul, '|');
        std::getline(ss, penulis, '|');
        std::getline(ss, tahun, '|');
        std::getline(ss, stok, '|');

        Buku b;

        b.kode = kode;
        b.judul = judul;
        b.penulis = penulis;
        b.tahun = std::stoi(tahun);
        b.stok = std::stoi(stok);

        tambah(db, b);
    }

    return true;
}

bool simpan(const Database& db, const std::string& path)
{
    std::ofstream out(path);

    if (!out.is_open())
    {
        return false;
    }

    for (int i = 0; i < db.jumlah; i++)
    {
        out
            << db.items[i].kode << '|'
            << db.items[i].judul << '|'
            << db.items[i].penulis << '|'
            << db.items[i].tahun << '|'
            << db.items[i].stok << '\n';
    }

    return true;
}