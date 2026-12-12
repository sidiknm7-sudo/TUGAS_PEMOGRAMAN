#include <cstddef>
#include <iostream>

int main () {
    int data[] = {10, 20, 30, 40, 50};
    int* p = data;

    std::cout << "*p = " << *p << '\n';
    std::cout << "*(p + 1) = " << *(p + 1) << '\n';
    std::cout << "*(p + 4) = " << *(p + 4) << '\n';

    p += 2;
    std::cout << "setelah p += 2, *p = " << *p << '\n';

    int* q = data + 4;
    std::ptrdiff_t jarak = q - p;
    std::cout << "q - p = " << jarak << "elemen\n";

    std::cout << " alamat p = " << p << '\n';
    std::cout << " alamat q = " << q << '\n';

    return 0;

}