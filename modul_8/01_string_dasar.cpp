#include <cstring>
#include <iostream>
#include <string>

int main () {

    char namaC[] = "Budi";
    std::string namaCpp = "Budi";

    std::cout << "array char : " << namaC << '\n';
    std::cout << "std::string: " << namaCpp << '\n';
    std::cout << "strlen(namaC) = " <<std::strlen(namaC) << '\n';
    std::cout << "sizeof (namaC) = " << sizeof(namaC) << '\n';
    std::cout << "namaCpp.size() = " << namaCpp.size() << '\n';

    namaC[0] = 'D';
    namaCpp[0] = 'D';
    std::cout << "setelah diubah : " << namaC << " " << namaCpp << '\n';

    std::string sapaan = "hallo, " + namaCpp + "!";
    std::cout << sapaan << '\n';

    if (namaCpp == "Dudi") {
        std::cout << "perbandingan std::string memakai ==\n";
    }

    return 0;
}