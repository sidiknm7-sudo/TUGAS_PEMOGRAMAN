#include <iostream>

int main () {

    int nilai[] = {70, 80, 90, 85, 75};
    int* p = nilai;

    std::cout << "p[0] = " << p[0] << '\n';
    std::cout << "(p + 2) = " << *(p + 2) << '\n';
    std::cout << "nilai[4] = " << nilai[4] << '\n';

    std::cout << "traversal dengan pointer: ";
    for (int* q = p; q < p + 5; ++q) {
        std::cout << *q << ' ';
    }
    std::cout << '\n';

    std::cout << "sizeof(nilai) = " << sizeof(nilai) << "bytes\n";
    std::cout << "sizeof(p) = " << sizeof(p) << "bytes\n";
    std::cout << "banyak elemen = " << sizeof(nilai) / sizeof(nilai[0]) << '\n';

    return 0;
}