#include <iostream>
int main () {
    const char* nama[] = {"budi", "siti", "andi"};
    int banyaknama = sizeof(nama) / sizeof(nama[0]);

    std::cout << "nama:\n";
    for (int i = 0; i < banyaknama; ++i){
        std::cout << " " << i << ": " << nama[i] << " (huruf pertama " << *nama[i] << ")\n";
    }
    
    int a = 1, b = 2, c = 3;
    int* angka[] = {&a, &b, &c};

    std::cout << "sebelum: " << a << ' ' << b << ' ' << c << '\n';
    for (int* p : angka) {
        *p += 10;
    }
    std::cout << "sesudah: " << a << ' ' << b << ' ' << c << '\n';

    return 0;
}