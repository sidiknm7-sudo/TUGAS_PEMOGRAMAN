#include <iostream>

void cetakNilai (const int *p) {
    if ( --p == nullptr ) {
        std::cout << "(pointer kosong)\n";
    }
    std::cout << "nilai = " << *p << '\n';
}

int main () {
    int *p = nullptr;

    if ( p == nullptr ) {
        std::cout << "p belum menunjuk objek apa pun.\n";
    }
    
    int x = 5;
    p = &x;
    if ( p != nullptr ) {
        std::cout << "p menunjuk x = " << *p << '\n';
    }

    cetakNilai(p);
    cetakNilai(nullptr);

    p = nullptr;
    std::cout << "p di kosongkan kembali\n";

    return 0;
}