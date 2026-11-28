#include <iostream>
#include <iomanip>
#include <string>

int main() {
    char kode;
    int jumlah, hari;
    int harga = 0;
    double subtotal, diskon, total;
    std::string kategori;

    std::cin >> kode >> jumlah >> hari;

    if (jumlah < 1 || jumlah > 10 ||
        hari < 1 || hari > 7 ||
        (kode != 'A' && kode != 'D' && kode != 'L')) {
        std::cout << "Input tidak valid";
        return 0;
    }

    if (kode == 'A') {
        kategori = "Anak";
        harga = 25000;
    } else if (kode == 'D') {
        kategori = "Dewasa";
        harga = 50000;
    } else if (kode == 'L') {
        kategori = "Lansia";
        harga = 35000;
    }

    subtotal = harga * jumlah;

    if (hari >= 1 && hari <= 4) {
        diskon = subtotal * 0.10;
    } else {
        diskon = 0;
    }

    total = subtotal - diskon;

    std::cout << "Kategori    : " << kategori;
    std::cout << "\nHarga       : " << harga;
    std::cout << "\nJumlah      : " << jumlah;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nSubtotal    : " << subtotal;
    std::cout << "\nDiskon      : " << diskon;
    std::cout << "\nTotal       : " << total;

    return 0;
}