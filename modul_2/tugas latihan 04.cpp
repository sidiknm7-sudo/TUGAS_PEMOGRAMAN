#include <iostream>
#include <iomanip>

int main() {
    double nilai1, nilai2, nilai3;

    std::cout << "Masukkan nilai ujian 1: ";
    std::cin >> nilai1;
    std::cout << "Masukkan nilai ujian 2: ";
    std::cin >> nilai2;
    std::cout << "Masukkan nilai ujian 3: ";
    std::cin >> nilai3;

    // Menghitung rata-rata
    double rata_rata = (nilai1 + nilai2 + nilai3) / 3.0;

    // Menampilkan hasil
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Rata-rata nilai   : " << rata_rata << "\n";

    return 0;
}