#include <iostream>
#include <fstream>
#include "Kategori.h"

using namespace std;

int main() {

    ifstream fileKategori;

    Kategori daftarKategori[MAX_KATEGORI];
    Kategori k;

    int jumlahKategori = 0;
    int jumlahTidakValid = 0;

    string namaKategori;

    fileKategori.open("Data/amazon_categories.csv");

    if (!fileKategori.is_open()) {

        cout << "Gagal membuka file kategori!" << endl;

        return 1;
    }

    cout << "====================================" << endl;
    cout << "       AMAZON CATEGORY READER" << endl;
    cout << "====================================" << endl;

    if (!BacaHeaderKategori(fileKategori)) {

        cout << "Header kategori tidak sesuai!" << endl;

        fileKategori.close();

        return 1;
    }

    cout << "Header kategori berhasil dibaca." << endl;

    while (
        jumlahKategori < MAX_KATEGORI &&
        BacaKategoriCSV(fileKategori, k)
    ) {

        if (IsValidKategori(k)) {

            daftarKategori[jumlahKategori] = k;

            jumlahKategori++;

        }
        else {

            jumlahTidakValid++;
        }
    }

    fileKategori.close();

    cout << endl;

    cout << "JUMLAH KATEGORI" << endl;
    cout << "====================================" << endl;

    cout << "Kategori berhasil dibaca : "
         << jumlahKategori << endl;

    cout << "Kategori tidak valid     : "
         << jumlahTidakValid << endl;

    cout << endl;

    cout << "10 KATEGORI PERTAMA" << endl;
    cout << "====================================" << endl;

    for (int i = 0; i < 10 && i < jumlahKategori; i++) {

        cout << GetIDKategori(daftarKategori[i])
             << " - "
             << GetNamaKategori(daftarKategori[i])
             << endl;
    }

    cout << endl;

    cout << "PENGUJIAN PENCARIAN KATEGORI" << endl;
    cout << "====================================" << endl;

    if (
        CariNamaKategori(
            daftarKategori,
            jumlahKategori,
            104,
            namaKategori
        )
    ) {

        cout << "ID Kategori   : 104" << endl;
        cout << "Nama Kategori : " << namaKategori << endl;

    }
    else {

        cout << "Kategori tidak ditemukan." << endl;
    }

    return 0;
}