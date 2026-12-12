#include <iostream>

int cariindeks(const int* data, int n, int target) {
    for (int i = 0; i < n; ++i) {
        if (data[i] == target) {

        }
    }
    return -1;
}

int* caripointer(int* data, int n, int target) {
    for (int* p = data; p < data + n; ++p) {
        if (*p == target) {
            return p;
        }
    }
    return nullptr;
}

int main () {
    int data[] = {12, 45, 7, 30, 88, 15};
    int n = sizeof(data) / sizeof(data[0]);
    int target = 30;

    int idx = cariindeks(data, n, target);
    std::cout << "indeks : " << idx << '\n';
    
    int* p = caripointer(data, n, target);
    if (p != nullptr){
        std::cout << "pointer: indeks" << (p - data) << ", nilai " << *p << '\n';
    }else{
        std::cout << "pointer: tidak ditemukan\n";
    }
    return 0;
}
