#include <iostream>
#include <iomanip>
#include <limits>
#include <new>


const int MAKS = 40;


int inputAngka(const char* pesan) {
    int nilai;

    while (true) {
        std::cout << pesan;
        std::cin >> nilai;

        if (std::cin.fail()) {
            std::cout << "Input harus berupa angka!\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );
        } else {
            return nilai;
        }
    }
}


int** buatCitra(int baris, int kolom) {
    int** citra = new (std::nothrow) int*[baris];

    if (citra == nullptr) {
        return nullptr;
    }

    for (int i = 0; i < baris; i++) {
        citra[i] = new (std::nothrow) int[kolom];

        if (citra[i] == nullptr) {
            for (int j = 0; j < i; j++) {
                delete[] citra[j];
            }

            delete[] citra;
            return nullptr;
        }
    }

    return citra;
}


void hapusCitra(int**& citra, int baris) {
    if (citra == nullptr) {
        return;
    }

    for (int i = 0; i < baris; i++) {
        delete[] citra[i];
    }

    delete[] citra;
    citra = nullptr;
}


void inputCitra(int** citra, int baris, int kolom) {
    std::cout << "\n=== INPUT CITRA ===\n";

    for (int i = 0; i < baris; i++) {
        for (int j = 0; j < kolom; j++) {
            int nilai;

            do {
                nilai = inputAngka("Masukkan pixel (0-255): ");

                if (nilai < 0 || nilai > 255) {
                    std::cout << "Pixel harus 0 sampai 255!\n";
                }

            } while (nilai < 0 || nilai > 255);

            citra[i][j] = nilai;
        }
    }
}


void tampilkanCitra(
    const int* const citra[],
    int baris,
    int kolom
) {
    std::cout << "\n=== HASIL CITRA GRAYSCALE ===\n";

    for (int i = 0; i < baris; i++) {
        for (int j = 0; j < kolom; j++) {
            std::cout << std::setw(5)
                      << citra[i][j];
        }

        std::cout << '\n';
    }
}


int batasPixel(long long nilai) {
    if (nilai < 0) {
        return 0;
    }

    if (nilai > 255) {
        return 255;
    }

    return static_cast<int>(nilai);
}


void inversCitra(int** citra, int baris, int kolom) {
    for (int i = 0; i < baris; i++) {
        for (int j = 0; j < kolom; j++) {
            citra[i][j] = 255 - citra[i][j];
        }
    }

    std::cout << "\nInvers berhasil!\n";
}

// Operasi kecerahan
void kecerahanCitra(
    int** citra,
    int baris,
    int kolom,
    int delta
) {
    for (int i = 0; i < baris; i++) {
        for (int j = 0; j < kolom; j++) {
            citra[i][j] = batasPixel(
                static_cast<long long>(citra[i][j]) + delta
            );
        }
    }

    std::cout << "\nKecerahan berhasil diubah!\n";
}


void thresholdCitra(
    int** citra,
    int baris,
    int kolom,
    int ambang
) {
    for (int i = 0; i < baris; i++) {
        for (int j = 0; j < kolom; j++) {
            if (citra[i][j] >= ambang) {
                citra[i][j] = 255;
            } else {
                citra[i][j] = 0;
            }
        }
    }

    std::cout << "\nThreshold berhasil!\n";
}


void flipHorizontal(
    int** citra,
    int baris,
    int kolom
) {
    for (int i = 0; i < baris; i++) {
        for (int j = 0; j < kolom / 2; j++) {
            int sementara = citra[i][j];

            citra[i][j] = citra[i][kolom - 1 - j];

            citra[i][kolom - 1 - j] = sementara;
        }
    }

    std::cout << "\nFlip horizontal berhasil!\n";
}


void statistikCitra(
    const int* const citra[],
    int baris,
    int kolom
) {
    int minimum = citra[0][0];
    int maksimum = citra[0][0];

    long long total = 0;
    int jumlahPixel = baris * kolom;

    for (int i = 0; i < baris; i++) {
        for (int j = 0; j < kolom; j++) {
            int nilai = citra[i][j];

            if (nilai < minimum) {
                minimum = nilai;
            }

            if (nilai > maksimum) {
                maksimum = nilai;
            }

            total += nilai;
        }
    }

    double rataRata =
        static_cast<double>(total) / jumlahPixel;

    std::cout << "\n=== STATISTIK CITRA ===\n";
    std::cout << "Minimum  : " << minimum << '\n';
    std::cout << "Maksimum : " << maksimum << '\n';
    std::cout << "Rata-rata: "
              << std::fixed << std::setprecision(2)
              << rataRata << '\n';
}


int main() {
    int baris, kolom;
    int pilihan;

    std::cout << "====================================\n";
    std::cout << "      PENGELOLAAN CITRA GRAYSCALE\n";
    std::cout << "====================================\n";

    
    do {
        baris = inputAngka("Masukkan baris (1-40): ");
        kolom = inputAngka("Masukkan kolom (1-40): ");

        if (baris < 1 || baris > MAKS ||
            kolom < 1 || kolom > MAKS) {
            std::cout << "Ukuran harus 1-40!\n";
        }

    } while (baris < 1 || baris > MAKS ||
             kolom < 1 || kolom > MAKS);

    
    int** citra = buatCitra(baris, kolom);

    if (citra == nullptr) {
        std::cout << "Alokasi memori gagal!\n";
        return 1;
    }

    
    inputCitra(citra, baris, kolom);

    
    const int* tampilan[MAKS];

    for (int i = 0; i < baris; i++) {
        tampilan[i] = citra[i];
    }

    
    do {
        std::cout << "\n====================================\n";
        std::cout << "             MENU UTAMA\n";
        std::cout << "====================================\n";
        std::cout << "1. Tampilkan Citra\n";
        std::cout << "2. Invers Citra\n";
        std::cout << "3. Ubah Kecerahan\n";
        std::cout << "4. Threshold\n";
        std::cout << "5. Flip Horizontal\n";
        std::cout << "6. Statistik Citra\n";
        std::cout << "0. Keluar\n";
        std::cout << "====================================\n";

        pilihan = inputAngka("Pilih menu: ");

        switch (pilihan) {

            case 1:
                tampilkanCitra(tampilan, baris, kolom);
                break;

            case 2:
                inversCitra(citra, baris, kolom);
                tampilkanCitra(tampilan, baris, kolom);
                break;

            case 3: {
                int delta = inputAngka(
                    "Masukkan delta kecerahan (+/-): "
                );

                kecerahanCitra(
                    citra, baris, kolom, delta
                );

                tampilkanCitra(tampilan, baris, kolom);
                break;
            }

            case 4: {
                int ambang;

                do {
                    ambang = inputAngka(
                        "Masukkan ambang (0-255): "
                    );

                    if (ambang < 0 || ambang > 255) {
                        std::cout << "Ambang harus 0-255!\n";
                    }

                } while (ambang < 0 || ambang > 255);

                thresholdCitra(
                    citra, baris, kolom, ambang
                );

                tampilkanCitra(tampilan, baris, kolom);
                break;
            }

            case 5:
                flipHorizontal(citra, baris, kolom);
                tampilkanCitra(tampilan, baris, kolom);
                break;

            case 6:
                statistikCitra(tampilan, baris, kolom);
                break;

            case 0:
                std::cout << "\nProgram selesai.\n";
                break;

            default:
                std::cout << "\nMenu tidak tersedia!\n";
        }

    } while (pilihan != 0);

    
    hapusCitra(citra, baris);

    std::cout << "Memori berhasil dibebaskan.\n";

    return 0;
}
