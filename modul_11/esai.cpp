#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <new>

using namespace std;


struct Buku {
    string kode;
    string judul;
    string penulis;
    int tahun;
    int stok;
};


string inputTeks(string pesan) {
    string teks;

    do {
        cout << pesan;
        getline(cin, teks);

        if (teks.empty()) {
            cout << "Data tidak boleh kosong!\n";
        }

    } while (teks.empty());

    return teks;
}


int inputAngka(string pesan) {
    int angka;

    while (true) {
        cout << pesan;
        cin >> angka;

        if (cin.fail()) {
            cout << "Masukkan angka yang benar!\n";
            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );
        } else {
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );
            return angka;
        }
    }
}


int cariIndex(
    const Buku* daftar,
    int jumlah,
    string kode
) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].kode == kode) {
            return i;
        }
    }

    return -1;
}


void tampilkanBuku(
    const Buku* daftar,
    int jumlah
) {
    if (jumlah == 0) {
        cout << "\nBelum ada data buku.\n";
        return;
    }

    cout << "\n========== DAFTAR BUKU ==========\n";

    cout << left
         << setw(12) << "Kode"
         << setw(24) << "Judul"
         << setw(20) << "Penulis"
         << setw(8) << "Tahun"
         << setw(6) << "Stok" << endl;

    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < jumlah; i++) {
        cout << left
             << setw(12) << daftar[i].kode
             << setw(24) << daftar[i].judul
             << setw(20) << daftar[i].penulis
             << setw(8) << daftar[i].tahun
             << setw(6) << daftar[i].stok << endl;
    }
}


void tambahBuku(
    Buku*& daftar,
    int& jumlah,
    int& kapasitas
) {
    Buku baru;

    cout << "\n========== TAMBAH BUKU ==========\n";

    baru.kode = inputTeks("Kode buku    : ");

    
    if (cariIndex(daftar, jumlah, baru.kode) != -1) {
        cout << "Kode buku sudah digunakan!\n";
        return;
    }

    baru.judul = inputTeks("Judul buku   : ");
    baru.penulis = inputTeks("Nama penulis : ");

    
    do {
        baru.tahun = inputAngka("Tahun (1900-2100): ");

        if (baru.tahun < 1900 || baru.tahun > 2100) {
            cout << "Tahun tidak valid!\n";
        }

    } while (baru.tahun < 1900 || baru.tahun > 2100);

    
    do {
        baru.stok = inputAngka("Stok (0-1000): ");

        if (baru.stok < 0 || baru.stok > 1000) {
            cout << "Stok tidak valid!\n";
        }

    } while (baru.stok < 0 || baru.stok > 1000);

    
    if (jumlah == kapasitas) {
        int kapasitasBaru = kapasitas * 2;

        Buku* dataBaru =
            new (nothrow) Buku[kapasitasBaru];

        if (dataBaru == NULL) {
            cout << "Alokasi memori gagal!\n";
            return;
        }

        for (int i = 0; i < jumlah; i++) {
            dataBaru[i] = daftar[i];
        }

        delete[] daftar;

        daftar = dataBaru;
        kapasitas = kapasitasBaru;
    }

    daftar[jumlah] = baru;
    jumlah++;

    cout << "Buku berhasil ditambahkan!\n";
}


void cariBuku(
    const Buku* daftar,
    int jumlah
) {
    cout << "\n========== CARI BUKU ==========\n";

    string kode = inputTeks("Masukkan kode buku: ");

    int index = cariIndex(daftar, jumlah, kode);

    if (index == -1) {
        cout << "Buku tidak ditemukan!\n";
    } else {
        cout << "\nBuku ditemukan!\n";
        cout << "Kode    : " << daftar[index].kode << endl;
        cout << "Judul   : " << daftar[index].judul << endl;
        cout << "Penulis : " << daftar[index].penulis << endl;
        cout << "Tahun   : " << daftar[index].tahun << endl;
        cout << "Stok    : " << daftar[index].stok << endl;
    }
}


void pinjamBuku(
    Buku* daftar,
    int jumlah
) {
    cout << "\n========== PINJAM BUKU ==========\n";

    string kode = inputTeks("Masukkan kode buku: ");

    int index = cariIndex(daftar, jumlah, kode);

    if (index == -1) {
        cout << "Buku tidak ditemukan!\n";
    }
    else if (daftar[index].stok == 0) {
        cout << "Stok buku habis!\n";
    }
    else {
        daftar[index].stok--;

        cout << "Buku berhasil dipinjam!\n";
        cout << "Sisa stok: "
             << daftar[index].stok << endl;
    }
}


void kembalikanBuku(
    Buku* daftar,
    int jumlah
) {
    cout << "\n========== KEMBALIKAN BUKU ==========\n";

    string kode = inputTeks("Masukkan kode buku: ");

    int index = cariIndex(daftar, jumlah, kode);

    if (index == -1) {
        cout << "Buku tidak ditemukan!\n";
    }
    else if (daftar[index].stok == 1000) {
        cout << "Stok sudah mencapai batas maksimum!\n";
    }
    else {
        daftar[index].stok++;

        cout << "Buku berhasil dikembalikan!\n";
        cout << "Stok sekarang: "
             << daftar[index].stok << endl;
    }
}


void urutkanBuku(
    Buku* daftar,
    int jumlah
) {
    for (int i = 0; i < jumlah - 1; i++) {

        for (int j = 0; j < jumlah - i - 1; j++) {

            if (daftar[j].tahun > daftar[j + 1].tahun) {

                Buku sementara = daftar[j];

                daftar[j] = daftar[j + 1];

                daftar[j + 1] = sementara;
            }
        }
    }

    cout << "Buku berhasil diurutkan berdasarkan tahun!\n";
}


int main() {

    int jumlah = 0;
    int kapasitas = 2;
    int pilihan;

    
    Buku* daftar = new (nothrow) Buku[kapasitas];

    if (daftar == NULL) {
        cout << "Alokasi memori gagal!\n";
        return 1;
    }

    do {
        cout << "\n====================================\n";
        cout << "     SISTEM MANAJEMEN PERPUSTAKAAN\n";
        cout << "====================================\n";

        cout << "1. Tambah Buku\n";
        cout << "2. Tampilkan Semua Buku\n";
        cout << "3. Cari Buku\n";
        cout << "4. Pinjam Buku\n";
        cout << "5. Kembalikan Buku\n";
        cout << "6. Urutkan Berdasarkan Tahun\n";
        cout << "0. Keluar\n";

        cout << "====================================\n";

        pilihan = inputAngka("Pilih menu: ");

        switch (pilihan) {

            case 1:
                tambahBuku(daftar, jumlah, kapasitas);
                break;

            case 2:
                tampilkanBuku(daftar, jumlah);
                break;

            case 3:
                cariBuku(daftar, jumlah);
                break;

            case 4:
                pinjamBuku(daftar, jumlah);
                break;

            case 5:
                kembalikanBuku(daftar, jumlah);
                break;

            case 6:
                urutkanBuku(daftar, jumlah);
                tampilkanBuku(daftar, jumlah);
                break;

            case 0:
                cout << "Program selesai. Terima kasih!\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);

    
    delete[] daftar;
    daftar = NULL;

    cout << "Memori berhasil dibebaskan!\n";

    return 0;
}
