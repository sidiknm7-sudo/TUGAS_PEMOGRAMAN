#include <iostream>

void cetakrentang(const int* begin, const int* end){
    for (const int* p = begin; p != end; ++p) {
        std::cout << *p << ' ';
    }
    std::cout << '\n';
}

int jumlahrentang(const int* begin, const int* end) {
    int total = 0;
    for (const int* p = begin; p != end; ++p) {
        total += *p;
    }
    return total;
}

int main () {
    int data[] = {10, 20, 30, 40, 50, 60};
    int n = sizeof(data) / sizeof(data)[0];

    std::cout << "seluruh : ";
    cetakrentang(data, data + n);

    std::cout << "indeks 1..3 :";
    cetakrentang(data + 1, data + 4);

    std::cout << "indeks 3.. akhir :";
    cetakrentang(data + 3, data + n);

    std::cout << "jumalah 1..3 = " << jumlahrentang(data + 1, data + 4) << '\n';
    std::cout << " rentang kosong: ";
    cetakrentang(data + 2, data + 2);

    return 0;

}