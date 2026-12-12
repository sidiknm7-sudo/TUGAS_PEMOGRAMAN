#include <iostream>
#include <string>
#include <cctype>

std::string normalisasiNama(std::string nama) {
    std::string hasil = "";
    bool awalKata = true;
    bool spasi = false;

    for (char c : nama) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            if (!hasil.empty() && !spasi) {
                hasil += ' ';
            }
            spasi = true;
            awalKata = true;
        } else {
            if (awalKata) {
                hasil += static_cast<char>(
                    std::toupper(static_cast<unsigned char>(c))
                );
            } else {
                hasil += static_cast<char>(
                    std::tolower(static_cast<unsigned char>(c))
                );
            }
            awalKata = false;
            spasi = false;
        }
    }

    if (!hasil.empty() && hasil.back() == ' ')
        hasil.pop_back();

    return hasil;
}

bool validasiNama(std::string nama) {
    if (nama.length() < 3 || nama.length() > 60)
        return false;

    for (char c : nama) {
        if (!std::isalpha(static_cast<unsigned char>(c))
            && c != ' ')
            return false;
    }

    return true;
}

bool validasiUsername(std::string username) {
    if (username.length() < 4 || username.length() > 20)
        return false;

    if (!std::isalpha(
        static_cast<unsigned char>(username[0])))
        return false;

    for (char c : username) {
        if (!std::isalnum(static_cast<unsigned char>(c))
            && c != '_')
            return false;
    }

    return true;
}

bool validasiEmail(std::string email) {
    if (email.empty() ||
        email.find(' ') != std::string::npos)
        return false;

    std::size_t posisi = email.find('@');

    if (posisi == std::string::npos ||
        posisi == 0 ||
        posisi == email.length() - 1)
        return false;

    if (email.find('@', posisi + 1) !=
        std::string::npos)
        return false;

    std::string domain = email.substr(posisi + 1);

    if (domain.find('.') == std::string::npos)
        return false;

    if (domain[0] == '.' || domain.back() == '.')
        return false;

    return true;
}

int kekuatanPassword(std::string password) {
    int skor = 0;
    bool besar = false;
    bool kecil = false;
    bool angka = false;
    bool simbol = false;

    if (password.length() >= 8)
        skor++;

    if (password.length() >= 12)
        skor++;

    for (char c : password) {
        if (std::isupper(static_cast<unsigned char>(c)))
            besar = true;
        else if (std::islower(static_cast<unsigned char>(c)))
            kecil = true;
        else if (std::isdigit(static_cast<unsigned char>(c)))
            angka = true;
        else
            simbol = true;
    }

    if (besar) skor++;
    if (kecil) skor++;
    if (angka) skor++;
    if (simbol) skor++;

    return skor;
}

bool validasiPassword(std::string password) {
    bool besar = false;
    bool kecil = false;
    bool angka = false;

    for (char c : password) {
        if (std::isupper(static_cast<unsigned char>(c)))
            besar = true;

        if (std::islower(static_cast<unsigned char>(c)))
            kecil = true;

        if (std::isdigit(static_cast<unsigned char>(c)))
            angka = true;
    }

    return password.length() >= 8 &&
           besar && kecil && angka;
}

std::string labelPassword(int skor) {
    if (skor >= 5)
        return "Kuat";
    else if (skor >= 3)
        return "Sedang";
    else
        return "Lemah";
}

std::string normalisasiTelepon(std::string nomor) {
    if (nomor.substr(0, 3) == "+62")
        nomor = "0" + nomor.substr(3);
    else if (nomor.substr(0, 2) == "62")
        nomor = "0" + nomor.substr(2);
    else if (nomor.substr(0, 1) == "8")
        nomor = "0" + nomor;

    return nomor;
}

bool validasiTelepon(std::string nomor) {
    if (nomor.length() < 10 || nomor.length() > 13)
        return false;

    if (nomor[0] != '0')
        return false;

    for (char c : nomor) {
        if (!std::isdigit(static_cast<unsigned char>(c)))
            return false;
    }

    return true;
}

std::string samarkanEmail(std::string email) {
    std::size_t posisi = email.find('@');

    return email.substr(0, 2) + "***" +
           email.substr(posisi);
}

void pendaftaran() {
    std::string nama, username, email;
    std::string password, telepon;

    std::cout << "\n=== PENDAFTARAN AKUN ===\n";

    std::cout << "Nama lengkap : ";
    std::getline(std::cin, nama);

    nama = normalisasiNama(nama);

    if (!validasiNama(nama)) {
        std::cout << "Nama tidak valid!\n";
        return;
    }

    std::cout << "Username     : ";
    std::getline(std::cin, username);

    if (!validasiUsername(username)) {
        std::cout << "Username tidak valid!\n";
        return;
    }

    std::cout << "Email        : ";
    std::getline(std::cin, email);

    if (!validasiEmail(email)) {
        std::cout << "Email tidak valid!\n";
        return;
    }

    std::cout << "Password     : ";
    std::getline(std::cin, password);

    if (!validasiPassword(password)) {
        std::cout << "Password tidak valid!\n";
        return;
    }

    int skor = kekuatanPassword(password);

    std::cout << "Nomor telepon: ";
    std::getline(std::cin, telepon);

    telepon = normalisasiTelepon(telepon);

    if (!validasiTelepon(telepon)) {
        std::cout << "Nomor telepon tidak valid!\n";
        return;
    }

    std::cout << "\n=== PENDAFTARAN BERHASIL ===\n";
    std::cout << "Nama             : " << nama << '\n';
    std::cout << "Username         : " << username << '\n';
    std::cout << "Email            : "
              << samarkanEmail(email) << '\n';
    std::cout << "Kekuatan Password: "
              << labelPassword(skor) << '\n';
    std::cout << "Nomor Telepon    : " << telepon << '\n';
}

int main() {
    std::string pilihan;

    do {
        std::cout << "\n============================\n";
        std::cout << " SISTEM PENDAFTARAN AKUN\n";
        std::cout << "============================\n";
        std::cout << "1. Daftar Akun\n";
        std::cout << "2. Keluar\n";
        std::cout << "Pilih menu: ";

        std::getline(std::cin, pilihan);

        if (pilihan == "1") {
            pendaftaran();
        }
        else if (pilihan == "2") {
            std::cout << "Terima kasih!\n";
        }
        else {
            std::cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != "2");

    return 0;
}
