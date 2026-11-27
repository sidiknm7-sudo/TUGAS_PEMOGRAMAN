#include <iostream>

const double PI = 3.14159265358979323846;

double luasLingkaran(double r);
double kelilingLingkaran(double r);

int main() {
    double r;
    std::cout << "Masukkan jari-jari: ";
    std::cin >> r;

    if (r < 0) {
        std::cout << "Jari-jari tidak boleh negatif.\n";
        return 1;
    }

    std::cout << "Luas lingkaran    : " << luasLingkaran(r) << '\n';
    std::cout << "Keliling lingkaran: " << kelilingLingkaran(r) << '\n';

    return 0;
}

double luasLingkaran(double r) {
    return PI * r * r;
}

double kelilingLingkaran(double r) {
    return 2.0 * PI * r;
}