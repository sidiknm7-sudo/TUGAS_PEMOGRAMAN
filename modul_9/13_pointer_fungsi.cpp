#include <iostream>

int tambah(int a, int b) {return a + b;}
int kurang(int a, int b) {return a - b;}
int kali(int a, int b) {return a * b;}

using operasi = int (*) (int, int);

int hitung(int a, int b, operasi op) {
    return op(a, b);
}

int main () {
    operasi op = tambah;
    std::cout << "tambah(7, 3) = " << op(7, 3) << '\n';

    op = kurang;
    std::cout << "kurang(7, 3) = " << op(7, 3) << '\n';

    op = kali;
    std::cout << "kali(7, 3) = " << op(7, 3) << '\n';

    operasi daftar[] = {tambah, kurang, kali};
    std::cout << "semua operasi dengan (8, 2) : ";
    for (operasi f : daftar) {
        std::cout << f(8, 2) << ' ';
    }
    std::cout << '\n';

    std::cout << "hitung (9, 4, kali) =  " << hitung(9, 4, kali) << '\n';

    return 0;
}