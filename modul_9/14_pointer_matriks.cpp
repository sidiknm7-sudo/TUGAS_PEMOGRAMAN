#include <iostream>

int** buatMatriks(int baris, int kolom) {
    int** m = new int*[baris];
    for (int i = 0; i < baris; ++i){
        m[i] = new int[kolom]();
    }
    return m;
}

void isiMatriks(int** m, int baris, int kolom) {
    for (int i = 0; i < baris; ++i) {
        for (int j = 0; j < kolom; ++j) {
            m[i][j] = (i + 1) * (j + 1);
        }
    }
}

void cetakmatriks(int** m, int baris, int kolom) {
    for (int i = 0; i < baris; ++i) {
        for (int j = 0; j < kolom; ++j) {
            std::cout << m[i][j] << '\t';
        }
        std::cout << '\n';
    }
}

void hapusmatriks(int**& m, int baris) {
    for (int i = 0; i < baris; ++i) {
       delete[] m[i];
    }
    delete[] m;
    m = nullptr;
}

int main () {
    int baris = 3;
    int kolom = 4;

    int** m = buatMatriks(baris, kolom);
    isiMatriks(m, baris, kolom);

    std::cout << "matriks " << baris << " x " << kolom << ":\n";
    cetakmatriks (m, baris, kolom);

    hapusmatriks(m, baris);
    std::cout << "setelah dihapus, m  == nullptr? " << (m == nullptr? "ya" : "tidak") << '\n';

    return 0;

} 