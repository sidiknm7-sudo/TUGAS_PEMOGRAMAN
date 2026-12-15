#include "buku.h"

void inisialisasi(Database& db, int kapasitas)
{
    db.items = new Buku[kapasitas];
    db.jumlah = 0;
    db.kapasitas = kapasitas;
}

void bebaskan(Database& db)
{
    delete[] db.items;

    db.items = nullptr;
    db.jumlah = 0;
    db.kapasitas = 0;
}

bool tambah(Database& db, const Buku& b)
{
    if (db.jumlah >= db.kapasitas)
    {
        return false;
    }

    db.items[db.jumlah] = b;
    ++db.jumlah;

    return true;
}

int cariKode(const Database& db,
             const std::string& kode)
{
    for (int i = 0; i < db.jumlah; i++)
    {
        if (db.items[i].kode == kode)
        {
            return i;
        }
    }

    return -1;
}

bool ubah(Database& db,
          const std::string& kode,
          const Buku& baru)
{
    int idx = cariKode(db, kode);

    if (idx == -1)
    {
        return false;
    }

    db.items[idx] = baru;

    return true;
}

bool hapus(Database& db,
           const std::string& kode)
{
    int idx = cariKode(db, kode);

    if (idx == -1)
    {
        return false;
    }

    for (int i = idx; i < db.jumlah - 1; i++)
    {
        db.items[i] = db.items[i + 1];
    }

    --db.jumlah;

    return true;
}

bool pinjam(Database& db,
            const std::string& kode)
{
    int idx = cariKode(db, kode);

    if (idx == -1)
    {
        return false;
    }

    if (db.items[idx].stok <= 0)
    {
        return false;
    }

    --db.items[idx].stok;

    return true;
}

bool kembali(Database& db,
             const std::string& kode)
{
    int idx = cariKode(db, kode);

    if (idx == -1)
    {
        return false;
    }

    ++db.items[idx].stok;

    return true;
}

void urutJudul(Database& db)
{
    for (int i = 0; i < db.jumlah; i++)
    {
        int min = i;

        for (int j = i + 1; j < db.jumlah; j++)
        {
            if (db.items[j].judul <
                db.items[min].judul)
            {
                min = j;
            }
        }

        Buku temp = db.items[i];
        db.items[i] = db.items[min];
        db.items[min] = temp;
    }
}

void urutTahun(Database& db)
{
    for (int i = 0; i < db.jumlah; i++)
    {
        int max = i;

        for (int j = i + 1; j < db.jumlah; j++)
        {
            if (db.items[j].tahun >
                db.items[max].tahun)
            {
                max = j;
            }
        }

        Buku temp = db.items[i];
        db.items[i] = db.items[max];
        db.items[max] = temp;
    }
}

int totalStok(const Database& db)
{
    int total = 0;

    for (int i = 0; i < db.jumlah; i++)
    {
        total += db.items[i].stok;
    }

    return total;
}