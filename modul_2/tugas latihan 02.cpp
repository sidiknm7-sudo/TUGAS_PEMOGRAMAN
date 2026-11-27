#include <iostream>
#include <iomanip>

int main() {
    int total_detik;

    // Meminta masukan total detik
    std::cout << "Masukkan total detik: ";
    std::cin >> total_detik;

    // Menghitung jam, menit, dan sisa detik
    int jam = total_detik / 3600;
    int sisa_detik = total_detik % 3600;
    int menit = sisa_detik / 60;
    int detik = sisa_detik % 60;

    // Menampilkan hasil dengan format JJ:MM:DD
    std::cout << "Format waktu: ";
    std::cout << std::setfill('0') 
              << std::setw(2) << jam << ":" 
              << std::setw(2) << menit << ":" 
              << std::setw(2) << detik << "\n";

    return 0;
}