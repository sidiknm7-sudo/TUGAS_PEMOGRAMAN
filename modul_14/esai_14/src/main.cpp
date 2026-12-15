#include <iostream>
#include <string>

#include "buku.h"
#include "felio.h"

int main()
{
    Database db;

    inisialisasi(db, 1000);

    muat(db, "data_buku.txt");

    int pilihan;

    do
    {
        std::cout << "\n=== SISTEM MANAJEMEN PERPUSTAKAAN ===\n";
        std::cout << "1. Tambah Buku\n";
        std::cout << "2. Tampilkan Buku\n";
        std::cout << "3. Cari Buku\n";
        std::cout << "4. Hapus Buku\n";
        std::cout << "5. Pinjam Buku\n";
        std::cout << "6. Kembalikan Buku\n";
        std::cout << "7. Urutkan Judul\n";
        std::cout << "8. Urutkan Tahun\n";
        std::cout << "9. Statistik\n";
        std::cout << "10. Simpan\n";
        std::cout << "11. Keluar\n";
        std::cout << "Pilihan : ";
        std::cin >> pilihan;

        std::cin.ignore();

        switch (pilihan)
        {
            case 1:
            {
                Buku b;

                std::cout << "Kode    : ";
                std::getline(std::cin, b.kode);

                std::cout << "Judul   : ";
                std::getline(std::cin, b.judul);

                std::cout << "Penulis : ";
                std::getline(std::cin, b.penulis);

                std::cout << "Tahun   : ";
                std::cin >> b.tahun;

                std::cout << "Stok    : ";
                std::cin >> b.stok;

                std::cin.ignore();

                if (tambah(db, b))
                {
                    std::cout << "Data berhasil ditambah.\n";
                }

                break;
            }

            case 2:
            {
                for (int i = 0; i < db.jumlah; i++)
                {
                    std::cout
                        << db.items[i].kode << " | "
                        << db.items[i].judul << " | "
                        << db.items[i].penulis << " | "
                        << db.items[i].tahun << " | "
                        << db.items[i].stok << '\n';
                }

                break;
            }

            case 3:
            {
                std::string kode;

                std::cout << "Kode Buku : ";
                std::getline(std::cin, kode);

                int idx = cariKode(db, kode);

                if (idx == -1)
                {
                    std::cout << "Data tidak ditemukan.\n";
                }
                else
                {
                    std::cout
                        << "Judul : "
                        << db.items[idx].judul
                        << '\n';
                }

                break;
            }

            case 4:
            {
                std::string kode;

                std::cout << "Kode Buku : ";
                std::getline(std::cin, kode);

                if (hapus(db, kode))
                {
                    std::cout << "Data berhasil dihapus.\n";
                }
                else
                {
                    std::cout << "Data tidak ditemukan.\n";
                }

                break;
            }

            case 5:
            {
                std::string kode;

                std::cout << "Kode Buku : ";
                std::getline(std::cin, kode);

                if (pinjam(db, kode))
                {
                    std::cout << "Buku berhasil dipinjam.\n";
                }
                else
                {
                    std::cout << "Stok habis atau buku tidak ditemukan.\n";
                }

                break;
            }

            case 6:
            {
                std::string kode;

                std::cout << "Kode Buku : ";
                std::getline(std::cin, kode);

                if (kembali(db, kode))
                {
                    std::cout << "Buku berhasil dikembalikan.\n";
                }
                else
                {
                    std::cout << "Buku tidak ditemukan.\n";
                }

                break;
            }

            case 7:
            {
                urutJudul(db);
                std::cout << "Data diurutkan berdasarkan judul.\n";
                break;
            }

            case 8:
            {
                urutTahun(db);
                std::cout << "Data diurutkan berdasarkan tahun.\n";
                break;
            }

            case 9:
            {
                std::cout << "Jumlah Judul : "
                          << db.jumlah << '\n';

                std::cout << "Total Stok : "
                          << totalStok(db) << '\n';

                break;
            }

            case 10:
            {
                if (simpan(db, "data_buku.txt"))
                {
                    std::cout << "Data berhasil disimpan.\n";
                }

                break;
            }

            case 11:
            {
                simpan(db, "data_buku.txt");
                std::cout << "Program selesai.\n";
                break;
            }

            default:
            {
                std::cout << "Pilihan tidak valid.\n";
            }
        }

    }
    while (pilihan != 11);

    bebaskan(db);

    return 0;
}