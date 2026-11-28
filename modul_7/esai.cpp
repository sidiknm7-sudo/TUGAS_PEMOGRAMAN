#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

const int JUMLAH_JAM = 6;
const int MAKS_SENSOR = 8;
const double SUHU_MIN = -10.0;
const double SUHU_MAKS = 60.0;

// Precondition : batasBawah <= batasAtas; std::cin dalam kondisi siap baca.
// Postcondition: mengembalikan nilai double valid di dalam [batasBawah, batasAtas],
//                serta membersihkan masukan non-angka atau di luar rentang.
double bacaAngkaRentang(double batasBawah, double batasAtas, const std::string& label) {
    double nilai;
    while (true) {
        std::cout << label;
        if (std::cin >> nilai && nilai >= batasBawah && nilai <= batasAtas) {
            return nilai;
        }
        std::cout << "  ! Masukan harus berupa angka antara " << batasBawah
                  << " dan " << batasAtas << " C.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Precondition : batasBawah <= batasAtas; std::cin dalam kondisi siap baca.
// Postcondition: mengembalikan bilangan bulat valid di dalam [batasBawah, batasAtas].
int bacaBulatRentang(int batasBawah, int batasAtas, const std::string& label) {
    int nilai;
    while (true) {
        std::cout << label;
        if (std::cin >> nilai && nilai >= batasBawah && nilai <= batasAtas) {
            return nilai;
        }
        std::cout << "  ! Masukan harus berupa bilangan bulat antara " << batasBawah
                  << " dan " << batasAtas << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR]; matriks data berukuran
//                [MAKS_SENSOR][JUMLAH_JAM].
// Postcondition: mengisi baris [0..jumlahSensor-1] dan kolom [0..JUMLAH_JAM-1]
//                pada data dengan suhu valid [-10.0, 60.0].
void bacaDataSensor(double data[][JUMLAH_JAM], int jumlahSensor) {
    std::cout << "\n--- Input Pembacaan Suhu Sensor (C) ---\n";
    for (int s = 0; s < jumlahSensor; ++s) {
        std::cout << "Sensor #" << (s + 1) << ":\n";
        for (int j = 0; j < JUMLAH_JAM; ++j) {
            std::string prompt = "  Jam ke-" + std::to_string(j + 1) + ": ";
            data[s][j] = bacaAngkaRentang(SUHU_MIN, SUHU_MAKS, prompt);
        }
    }
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR].
// Postcondition: mencetak seluruh pembacaan suhu dalam format tabel sensor x jam.
void tampilkanMatriks(const double data[][JUMLAH_JAM], int jumlahSensor) {
    std::cout << "\n=== MATRIKS PEMBACAAN SUHU (C) ===\n";
    std::cout << std::left << std::setw(10) << "Sensor" << std::right;
    for (int j = 0; j < JUMLAH_JAM; ++j) {
        std::cout << std::setw(8) << ("Jam " + std::to_string(j + 1));
    }
    std::cout << '\n';
    std::cout << std::string(10 + JUMLAH_JAM * 8, '-') << '\n';

    std::cout << std::fixed << std::setprecision(2);
    for (int s = 0; s < jumlahSensor; ++s) {
        std::cout << std::left << std::setw(10) << ("S" + std::to_string(s + 1))
                  << std::right;
        for (int j = 0; j < JUMLAH_JAM; ++j) {
            std::cout << std::setw(8) << data[s][j];
        }
        std::cout << '\n';
    }
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR] dan JUMLAH_JAM > 0.
// Postcondition: menghitung min, maks, dan rata-rata tiap sensor pada array output,
//                serta mengembalikan rata-rata keseluruhan seluruh pembacaan.
double hitungStatistik(const double data[][JUMLAH_JAM], int jumlahSensor,
                       double minSensor[], double maksSensor[], double rataSensor[]) {
    double totalSemua = 0.0;
    for (int s = 0; s < jumlahSensor; ++s) {
        double minimum = data[s][0];
        double maksimum = data[s][0];
        double jumlahBaris = 0.0;

        for (int j = 0; j < JUMLAH_JAM; ++j) {
            double nilai = data[s][j];
            if (nilai < minimum) minimum = nilai;
            if (nilai > maksimum) maksimum = nilai;
            jumlahBaris += nilai;
        }

        minSensor[s] = minimum;
        maksSensor[s] = maksimum;
        rataSensor[s] = jumlahBaris / static_cast<double>(JUMLAH_JAM);
        totalSemua += jumlahBaris;
    }

    int totalPembacaan = jumlahSensor * JUMLAH_JAM;
    return totalSemua / static_cast<double>(totalPembacaan);
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR].
// Postcondition: mencetak ringkasan statistik per sensor dan rata-rata keseluruhan.
void tampilkanStatistik(const double data[][JUMLAH_JAM], int jumlahSensor) {
    double minSensor[MAKS_SENSOR] = {};
    double maksSensor[MAKS_SENSOR] = {};
    double rataSensor[MAKS_SENSOR] = {};
    double rataKeseluruhan = hitungStatistik(data, jumlahSensor,
                                              minSensor, maksSensor, rataSensor);

    std::cout << "\n=== STATISTIK SUHU PER SENSOR ===\n";
    std::cout << std::left << std::setw(10) << "Sensor"
              << std::right << std::setw(12) << "Minimum"
              << std::setw(12) << "Maksimum"
              << std::setw(14) << "Rata-rata\n";
    std::cout << std::string(48, '-') << '\n';

    std::cout << std::fixed << std::setprecision(2);
    for (int s = 0; s < jumlahSensor; ++s) {
        std::cout << std::left << std::setw(10) << ("S" + std::to_string(s + 1))
                  << std::right << std::setw(12) << minSensor[s]
                  << std::setw(12) << maksSensor[s]
                  << std::setw(14) << rataSensor[s] << '\n';
    }
    std::cout << std::string(48, '-') << '\n';
    std::cout << "Rata-rata keseluruhan : " << rataKeseluruhan << " C\n";
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR].
// Postcondition: menampilkan semua pembacaan suhu yang lebih besar dari ambang.
void deteksiAnomali(const double data[][JUMLAH_JAM], int jumlahSensor, double ambang) {
    std::cout << "\n=== DETEKSI ANOMALI (SUHU > " << ambang << " C) ===\n";
    int jumlahAnomali = 0;

    std::cout << std::fixed << std::setprecision(2);
    for (int s = 0; s < jumlahSensor; ++s) {
        for (int j = 0; j < JUMLAH_JAM; ++j) {
            if (data[s][j] > ambang) {
                ++jumlahAnomali;
                std::cout << "  - Sensor " << (s + 1)
                          << ", Jam ke-" << (j + 1)
                          << ": " << data[s][j] << " C\n";
            }
        }
    }

    if (jumlahAnomali == 0) {
        std::cout << "Tidak ada pembacaan anomali di atas " << ambang << " C.\n";
    } else {
        std::cout << "Total anomali ditemukan: " << jumlahAnomali << '\n';
    }
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR]; urutan berkapasitas
//                minimal jumlahSensor.
// Postcondition: mengisi urutan dengan indeks sensor [0..jumlahSensor-1] terurut
//                menurun berdasarkan rata-rata suhu tanpa mengubah matriks data.
void urutkanPeringkatSensor(const double rataSensor[], int jumlahSensor, int urutan[]) {
    for (int i = 0; i < jumlahSensor; ++i) {
        urutan[i] = i;
    }

    for (int i = 0; i < jumlahSensor - 1; ++i) {
        int terbaik = i;
        for (int j = i + 1; j < jumlahSensor; ++j) {
            if (rataSensor[urutan[j]] > rataSensor[urutan[terbaik]]) {
                terbaik = j;
            }
        }
        if (terbaik != i) {
            int sementara = urutan[i];
            urutan[i] = urutan[terbaik];
            urutan[terbaik] = sementara;
        }
    }
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR].
// Postcondition: mencetak peringkat sensor dari rata-rata tertinggi ke terendah.
void tampilkanPeringkat(const double data[][JUMLAH_JAM], int jumlahSensor) {
    double minSensor[MAKS_SENSOR] = {};
    double maksSensor[MAKS_SENSOR] = {};
    double rataSensor[MAKS_SENSOR] = {};
    hitungStatistik(data, jumlahSensor, minSensor, maksSensor, rataSensor);

    int urutan[MAKS_SENSOR] = {};
    urutkanPeringkatSensor(rataSensor, jumlahSensor, urutan);

    std::cout << "\n=== PERINGKAT SENSOR (RATA-RATA MENURUN) ===\n";
    std::cout << std::left << std::setw(12) << "Peringkat"
              << std::setw(10) << "Sensor"
              << std::right << std::setw(14) << "Rata-rata (C)\n";
    std::cout << std::string(36, '-') << '\n';

    std::cout << std::fixed << std::setprecision(2);
    for (int p = 0; p < jumlahSensor; ++p) {
        int idx = urutan[p];
        std::cout << std::left << std::setw(12) << ("#" + std::to_string(p + 1))
                  << std::setw(10) << ("Sensor " + std::to_string(idx + 1))
                  << std::right << std::setw(14) << rataSensor[idx] << '\n';
    }
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR]; toleransi >= 0.0.
// Postcondition: mencari dan mencetak seluruh posisi (sensor, jam) yang cocok
//                dengan nilai target (selisih <= toleransi untuk keamanan double).
void cariPembacaan(const double data[][JUMLAH_JAM], int jumlahSensor, double target) {
    const double EPSILON = 1e-6;
    int ditemukan = 0;

    std::cout << "\n=== HASIL PENCARIAN SUHU " << target << " C ===\n";
    std::cout << std::fixed << std::setprecision(2);
    for (int s = 0; s < jumlahSensor; ++s) {
        for (int j = 0; j < JUMLAH_JAM; ++j) {
            double selisih = data[s][j] - target;
            if (selisih < 0.0) selisih = -selisih;
            if (selisih <= EPSILON) {
                ++ditemukan;
                std::cout << "  - Ditemukan di Sensor " << (s + 1)
                          << ", Jam ke-" << (j + 1)
                          << " (" << data[s][j] << " C)\n";
            }
        }
    }

    if (ditemukan == 0) {
        std::cout << "Pembacaan " << target << " C tidak ditemukan pada data sensor.\n";
    } else {
        std::cout << "Total posisi cocok: " << ditemukan << '\n';
    }
}

// Precondition : jumlahSensor berada pada [1, MAKS_SENSOR].
// Postcondition: mencetak laporan lengkap (matriks, statistik, dan peringkat sensor)
//                serta deteksi anomali untuk ambang yang diberikan.
void cetakLaporanLengkap(const double data[][JUMLAH_JAM], int jumlahSensor, double ambang) {
    std::cout << "\n" << std::string(56, '=') << '\n';
    std::cout << "          LAPORAN LENGKAP ANALISIS SENSOR IoT\n";
    std::cout << std::string(56, '=') << '\n';
    tampilkanMatriks(data, jumlahSensor);
    tampilkanStatistik(data, jumlahSensor);
    tampilkanPeringkat(data, jumlahSensor);
    deteksiAnomali(data, jumlahSensor, ambang);
    std::cout << std::string(56, '=') << '\n';
}

// Precondition : tidak ada.
// Postcondition: menampilkan menu utama aplikasi konsol.
void tampilkanMenu() {
    std::cout << "\n=== MENU DASBOR SENSOR IoT ===\n";
    std::cout << "1. Input / Perbarui Data Sensor\n";
    std::cout << "2. Tampilkan Matriks Pembacaan\n";
    std::cout << "3. Statistik per Sensor & Keseluruhan\n";
    std::cout << "4. Deteksi Anomali di Atas Ambang\n";
    std::cout << "5. Peringkat Sensor (Rata-rata Menurun)\n";
    std::cout << "6. Cari Pembacaan Suhu Tertentu\n";
    std::cout << "7. Cetak Laporan Lengkap\n";
    std::cout << "8. Keluar\n";
}

int main() {
    double dataSensor[MAKS_SENSOR][JUMLAH_JAM] = {};
    std::cout << "=== DASBOR ANALISIS DATA SENSOR IoT ===\n";
    int jumlahSensor = bacaBulatRentang(1, MAKS_SENSOR,
                                        "Masukkan jumlah sensor (1-8): ");
    bacaDataSensor(dataSensor, jumlahSensor);

    while (true) {
        tampilkanMenu();
        int pilihan = bacaBulatRentang(1, 8, "Pilih menu (1-8): ");

        if (pilihan == 1) {
            jumlahSensor = bacaBulatRentang(1, MAKS_SENSOR,
                                            "Masukkan jumlah sensor (1-8): ");
            bacaDataSensor(dataSensor, jumlahSensor);
        } else if (pilihan == 2) {
            tampilkanMatriks(dataSensor, jumlahSensor);
        } else if (pilihan == 3) {
            tampilkanStatistik(dataSensor, jumlahSensor);
        } else if (pilihan == 4) {
            double ambang = bacaAngkaRentang(SUHU_MIN, SUHU_MAKS,
                                             "Masukkan ambang suhu (-10 s.d. 60 C): ");
            deteksiAnomali(dataSensor, jumlahSensor, ambang);
        } else if (pilihan == 5) {
            tampilkanPeringkat(dataSensor, jumlahSensor);
        } else if (pilihan == 6) {
            double target = bacaAngkaRentang(SUHU_MIN, SUHU_MAKS,
                                             "Masukkan suhu yang dicari (-10 s.d. 60 C): ");
            cariPembacaan(dataSensor, jumlahSensor, target);
        } else if (pilihan == 7) {
            double ambang = bacaAngkaRentang(SUHU_MIN, SUHU_MAKS,
                                             "Masukkan ambang anomali untuk laporan (-10 s.d. 60 C): ");
            cetakLaporanLengkap(dataSensor, jumlahSensor, ambang);
        } else if (pilihan == 8) {
            std::cout << "Program selesai. Sampai jumpa!\n";
            break;
        }
    }

    return 0;
}