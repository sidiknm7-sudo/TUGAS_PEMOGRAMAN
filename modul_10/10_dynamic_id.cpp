#include <iostream>

void cetak(const int* data, int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << data[i] << ' ';
    }
    std::cout << '\n';
}

int main () {
    int n = 5;
    int* data = new int[n];

    for (int i = 0; i < n; ++i) {
        data[i] = (i + 1) * 10;
    }

    std::cout << "awal (" << n << ") : ";
    cetak(data, n);

    int baru = n * 2;
    int* lebihbesar = new int[baru];
    
    for (int i = 0; i < n; ++i) {
        lebihbesar[i] = data[i];
    }
    for (int i = n; i < baru; ++i) {
        lebihbesar[i] = 0;
    }

    delete[] data;
    data = lebihbesar;
    n = baru;

    std::cout << "setelah resize (" << n << "): ";
    cetak(data, n);

    delete[] data;
    data = nullptr;

    return 0;

}