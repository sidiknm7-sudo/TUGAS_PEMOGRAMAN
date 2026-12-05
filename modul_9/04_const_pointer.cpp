#include <iostream>

int main(){
    int nilai = 10;
    int lain = 20;

    const int* p1 = &nilai;
    std::cout << "p1 = " << *p1 << '\n';
    p1 = &lain;
    std::cout << "p1 setelah pindah = " << *p1 << '\n';

    int* const p2 = &nilai;
    *p2 = 15;
    std::cout << "nilai setelah *p2 = 15 : " << *p2 << '\n';

    const int* const p3 = &nilai;
    std::cout << "p3 = " << *p3 << '\n';

    return 0;
}