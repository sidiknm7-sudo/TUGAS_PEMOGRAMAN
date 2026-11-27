#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
using namespace std;

// Membaca bilangan bulat tervalidasi.
// Precondition: min dan max merupakan batas input yang valid.
// Postcondition: mengembalikan bilangan bulat dalam rentang min-max.
int inputInteger(string pesan, int min, int max) {
    int nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai) {
            if (nilai >= min && nilai <= max) {
                return nilai;
            }
            cout << "Input harus antara " << min
                 << " sampai " << max << "!\n";
        } else {
            cout << "Input harus berupa angka bulat!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Membaca nominal uang tervalidasi.
// Precondition: min dan max menentukan batas nominal.
// Postcondition: mengembalikan nominal dalam rentang tersebut.
double inputMoney(string pesan, double min, double max) {
    double nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai) {
            if (nilai >= min && nilai <= max) {
                return nilai;
            }
            cout << "Nominal harus antara Rp"
                 << min << " dan Rp" << max << "!\n";
        } else {
            cout << "Input harus berupa angka!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Menghitung subtotal satu jenis barang.
// Precondition: harga dan jumlah berada dalam batas aturan.
// Postcondition: mengembalikan hasil harga dikali jumlah.
double hitungSubtotal(double harga, int jumlah) {
    return harga * jumlah;
}

// Menentukan persentase diskon berdasarkan subtotal.
// Precondition: subtotal tidak negatif.
// Postcondition: mengembalikan persentase diskon 0, 5, 10, atau 15.
int tentukanDiskon(double subtotal) {
    if (subtotal >= 500000)
        return 15;
    else if (subtotal >= 250000)
        return 10;
    else if (subtotal >= 100000)
        return 5;
    else
        return 0;
}

// Menghitung nominal diskon.
// Precondition: subtotal tidak negatif dan diskon 0-15.
// Postcondition: mengembalikan nominal diskon.
double hitungDiskon(double subtotal, int persen) {
    return subtotal * persen / 100.0;
}

// Menghitung pajak 11% setelah diskon.
// Precondition: nilai setelah diskon tidak negatif.
// Postcondition: mengembalikan nominal pajak.
double hitungPajak(double nilaiSetelahDiskon) {
    return nilaiSetelahDiskon * 0.11;
}

// Meminta pembayaran sampai mencukupi total.
// Precondition: total pembayaran harus positif.
// Postcondition: mengembalikan uang kembalian.
double inputPembayaran(double total) {
    double bayar;

    do {
        bayar = inputMoney("Masukkan pembayaran: Rp",
                           0.01, 1000000000000.0);

        if (bayar < total) {
            cout << "Pembayaran kurang! Kekurangan: Rp"
                 << total - bayar << "\n";
        }
    } while (bayar < total);

    return bayar - total;
}

// Mencetak struk transaksi.
// Precondition: seluruh data transaksi sudah dihitung.
// Postcondition: menampilkan rincian transaksi dan pembayaran.
void cetakStruk(double subtotal, int persenDiskon,
                double diskon, double pajak,
                double total, double bayar,
                double kembalian) {
    cout << "\n========== STRUK PEMBELIAN ==========\n";
    cout << fixed << setprecision(2);

    cout << "Subtotal       : Rp" << subtotal << endl;
    cout << "Diskon (" << persenDiskon << "%) : Rp"
         << diskon << endl;
    cout << "Pajak (11%)    : Rp" << pajak << endl;
    cout << "-------------------------------------\n";
    cout << "Total          : Rp" << total << endl;
    cout << "Pembayaran     : Rp" << bayar << endl;
    cout << "Kembalian      : Rp" << kembalian << endl;
    cout << "=====================================\n";
    cout << "Terima kasih telah berbelanja!\n";
}

// Fungsi utama hanya mengatur alur program.
int main() {
    int pilihan;

    cout << fixed << setprecision(2);

    do {
        cout << "\n========== KASIR TOKO ==========\n";

        int jenis = inputInteger(
            "Masukkan jumlah jenis barang (1-100): ", 1, 100);

        double subtotal = 0;

        for (int i = 1; i <= jenis; i++) {
            cout << "\nBarang ke-" << i << endl;

            double harga = inputMoney(
                "Harga satuan (Rp1.000 - Rp100.000.000): ",
                1000, 100000000);

            int jumlah = inputInteger(
                "Jumlah barang (1-1000): ", 1, 1000);

            subtotal += hitungSubtotal(harga, jumlah);
        }

        int persenDiskon = tentukanDiskon(subtotal);
        double diskon = hitungDiskon(subtotal, persenDiskon);
        double setelahDiskon = subtotal - diskon;
        double pajak = hitungPajak(setelahDiskon);
        double total = setelahDiskon + pajak;

        cout << "\nTotal yang harus dibayar: Rp"
             << total << endl;

        double kembalian = inputPembayaran(total);

        // Pembayaran diperoleh dari total + kembalian.
        double bayar = total + kembalian;

        cetakStruk(subtotal, persenDiskon, diskon,
                   pajak, total, bayar, kembalian);

        pilihan = inputInteger(
            "\nTransaksi lagi? (1=Ya, 0=Tidak): ", 0, 1);

    } while (pilihan == 1);

    cout << "\nProgram kasir selesai.\n";

    return 0;
}