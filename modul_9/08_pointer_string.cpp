#include <cstddef>
#include <iostream>
#include <string>

std::size_t panjangManual(const char* s) {
    const char* p = s;
    while (*p != '\0') {
        ++p;
    }
    return static_cast<std::size_t>(p - s);
}

int main () {
    const char* teks = "pointer";

    std::cout << "karakter : ";
    for (const char* p = teks; *p != '\0'; ++p) {
        std::cout << *p << ' ';
    }
    std::cout << '\n';

    std::cout << "panjang manual = " << panjangManual(teks) << '\n';

    char buffer[] = "hallo";
    char* ubah = buffer;
    *ubah = 'j'; 
    std::cout << "buffer: " << buffer << '\n';

    std::string s = "c++";
    const char* c = s.c_str();
    std::cout << "c.str: " << c << " ( " << panjangManual(c) << " )\n";
    return 0;
}
