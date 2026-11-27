#include <iostream>
#include <iomanip>

int main() {
    double harga_barang, persentase_diskon;

    std::cout << "Masukkan harga barang      : ";
    std::cin >> harga_barang;
    std::cout << "Masukkan persentase diskon : ";
    std::cin >> persentase_diskon;

    // Menghitung potongan dan total bayar
    double besar_potongan = harga_barang * (persentase_diskon / 100.0);
    double harga_bayar = harga_barang - besar_potongan;

    // Menampilkan hasil dengan 2 angka desimal
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Besar Potongan Harga       : " << besar_potongan << "\n";
    std::cout << "Harga yang Harus Dibayar   : " << harga_bayar << "\n";

    return 0;
}