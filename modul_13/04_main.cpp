#include <iostream>
#include "counter.h"

int main () {
    tambah();
    tambah();
    tambah();
    std::cout << "nilai counter : " << nilai() << '\n';

    reset();
    std::cout << "setelah reset : " << nilai() << '\n';
    return 0;
}