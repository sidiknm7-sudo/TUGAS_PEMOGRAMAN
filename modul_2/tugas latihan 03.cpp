#include <iostream>
#include <iomanip>

int main() {
    double r;
    // Mendefinisikan PI sebagai konstanta
    const double PI = 3.141592653589793;

    std::cout << "Masukkan jari-jari lingkaran (r): ";
    std::cin >> r;

    // Menghitung luas dan keliling
    double luas = PI * r * r;
    double keliling = 2 * PI * r;

    // Menampilkan hasil dengan 2 angka desimal
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Luas lingkaran    : " << luas << "\n";
    std::cout << "Keliling lingkaran: " << keliling << "\n";

    return 0;
}