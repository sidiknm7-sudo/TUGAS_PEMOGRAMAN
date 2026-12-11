#include <iostream>
#include "geometri.h"

int main() {
    double r = 5.0;
    std::cout << "luas : " << geometri::luaslingkaran(r) << '\n';
    std::cout << "keliling   : " << geometri::kelilinglingkaran(r) << '\n';
    std::cout << "volume : " << geometri::volumelingkaran(r) << '\n';
    return 0;
}
