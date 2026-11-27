int main() {
    std::string nama;
    int nim;
    double ipk;

    // Meminta masukan dari pengguna
    std::cout << "Masukkan Nama : ";
    std::cin >> nama;
    std::cout << "Masukkan NIM : ";
    std::cin >> nim;
    std::cout << "Masukkan IPK : ";
    std::cin >> ipk;

    std::cout << "\n";
    // Menampilkan tabel biodata rata kiri
    std::cout << "========================================\n";
    std::cout << "| " << std::left << std::setw(15) << "Nama"     << " : " << std::setw(18) << nama << " |\n";
    std::cout << "| " << std::left << std::setw(15) << "NIM"      << " : " << std::setw(18) << nim  << " |\n";
    std::cout << "| " << std::left << std::setw(15) << "IPK"      << " : " << std::setw(18) << std::fixed << std::setprecision(2) << ipk << " |\n";
    std::cout << "========================================\n";

    return 0;
}