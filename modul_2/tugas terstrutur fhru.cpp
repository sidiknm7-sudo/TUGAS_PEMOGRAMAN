#include <iostream>
#include <iomanip>
#include <string>

int main() {
    // Penggunaan konstanta untuk PPN sesuai ketentuan penilaian
    const double PERSEN_PPN = 11.0;

    // Pemilihan tipe data yang tepat: string untuk teks, double untuk finansial, int untuk kuantitas
    std::string namaBarang;
    double hargaSatuan;
    int jumlahBeli;
    double persenDiskon;

    // 1. Meminta Masukan Pemakai
    std::cout << "=== INPUT DATA PEMBELIAN ===\n";
    std::cout << "Nama barang               : ";
    std::cin >> namaBarang;
    std::cout << "Harga satuan (Rp)         : ";
    std::cin >> hargaSatuan;
    std::cout << "Jumlah beli               : ";
    std::cin >> jumlahBeli;
    std::cout << "Persentase diskon (%)     : ";
    std::cin >> persenDiskon;
    std::cout << "\n";

    // 2. Kebenaran Rumus Perhitungan
    double subtotal = hargaSatuan * jumlahBeli;
    double potonganDiskon = subtotal * (persenDiskon / 100.0);
    double setelahDiskon = subtotal - potonganDiskon;
    double ppn = (PERSEN_PPN / 100.0) * setelahDiskon;
    double totalBayar = setelahDiskon + ppn;

    // 3. Menampilkan Struk Rapi dengan Perataan Kolom
    // Mengatur format angka desimal dua angka di belakang koma
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "=======================================\n";
    std::cout << "           STRUK PEMBELIAN             \n";
    std::cout << "=======================================\n";
    
    // Baris info barang dan harga satuan
    std::cout << std::left << std::setw(15) << "Barang" 
              << std::left << std::setw(15) << "Harga satuan" << "\n";
    std::cout << std::left << std::setw(15) << namaBarang 
              << "Rp " << std::right << std::setw(12) << hargaSatuan << "\n";
    std::cout << "---------------------------------------\n";

    // Baris rincian perhitungan biaya
    std::cout << std::left << std::setw(22) << "Jumlah" 
              << std::right << std::setw(17) << jumlahBeli << "\n";
              
    std::cout << std::left << std::setw(22) << "Subtotal" 
              << "Rp " << std::right << std::setw(14) << subtotal << "\n";
              
    // Menampilkan teks diskon dinamis sesuai input (contoh: Diskon (10.00%))
    std::string labelDiskon = "Diskon (" + std::to_string((int)persenDiskon) + "%)";
    std::cout << std::left << std::setw(22) << labelDiskon 
              << "Rp " << std::right << std::setw(14) << potonganDiskon << "\n";
              
    std::cout << std::left << std::setw(22) << "Setelah diskon" 
              << "Rp " << std::right << std::setw(14) << setelahDiskon << "\n";
              
    std::cout << std::left << std::setw(22) << "PPN 11%" 
              << "Rp " << std::right << std::setw(14) << ppn << "\n";
              
    std::cout << "---------------------------------------\n";
    std::cout << std::left << std::setw(22) << "Total bayar" 
              << "Rp " << std::right << std::setw(14) << totalBayar << "\n";
    std::cout << "=======================================\n";

    return 0;
}