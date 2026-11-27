#include <iostream>

int main() {
	int a, b;

	std::cout << "Masukkan nilai bilangan a: ";
	std::cin >> a;
	std::cout << "Masukkan nilai bilangan b: ";
	std::cin >> b;

	std::cout << "\n[Sebelum Ditukar]\n";
	std::cout << "a = " << a << ", b = " << b << "\n";

	// Proses penukaran menggunakan variabel sementara
	int temp = a;
	a = b;
	b = temp;

	std::cout << "\n[Setelah Ditukar]\n";
	std::cout << "a = " << a << ", b = " << b << "\n";

	return 0;
}