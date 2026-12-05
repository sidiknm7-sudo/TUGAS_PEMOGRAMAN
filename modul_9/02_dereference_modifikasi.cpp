#include <iostream>

int main () {

    int x = 45;
    int *p = &x;

    std::cout << "awal: x " << x << ", *p = " << *p << '\n';

    *p = 25;
    std::cout << "setelah *p = 25: x " << x << ", *p = " << *p << '\n';

    int y = 7;
    p = &y;
    *p += 5;
    std::cout << "y = " << y << ", *p = " << *p << '\n';

    int* q = p;
    *q = 100;
    std::cout << "setelah *q = 100: y " << y << ", *p = " << *p << '\n';

    std::cout << "x tetap = " << x << '\n';

    return 0;
} 