
#include <iostream>
#include <fstream>
#include "Produk.h"
#include "Kategori.h"

using namespace std;

int main() {

    ifstream fileProduk;
    ifstream fileKategori;

    Produk p;
    Kategori k;

    Kategori daftarKategori[MAX_KATEGORI];

    int jumlahKategori = 0;
    int jumlahProduk = 0;
    int jumlahTidakValid = 0;
    int kategoriTidakDitemukan = 0;

    string namaKategori;

    // Membuka file kategori
    fileKategori.open("Data/amazon_categories.csv");

    if (!fileKategori.is_open()) {
        cout << "Gagal membuka file kategori!" << endl;
        return 1;
    }

    if (!BacaHeaderKategori(fileKategori)) {
        cout << "Header kategori tidak sesuai!" << endl;
        fileKategori.close();
        return 1;
    }

    // Membaca seluruh kategori
    while (
        jumlahKategori < MAX_KATEGORI &&
        BacaKategoriCSV(fileKategori, k)
    ) {

        if (IsValidKategori(k)) {
            daftarKategori[jumlahKategori] = k;
            jumlahKategori++;
        }
    }

    fileKategori.close();

    // Membuka file produk
    fileProduk.open("Data/amazon_products.csv");

    if (!fileProduk.is_open()) {
        cout << "Gagal membuka file produk!" << endl;
        return 1;
    }

    if (!BacaHeaderProduk(fileProduk)) {
        cout << "Header produk tidak sesuai!" << endl;
        fileProduk.close();
        return 1;
    }

    cout << "========================================" << endl;
    cout << "       AMAZON PRODUCT INTEGRATION" << endl;
    cout << "========================================" << endl;

    cout << "Kategori berhasil dimuat : "
         << jumlahKategori << endl;

    cout << endl;

    // Membaca 20 produk pertama
    while (
        jumlahProduk < 20 &&
        BacaProdukCSV(fileProduk, p)
    ) {

        if (IsValidProduk(p)) {

            TampilProduk(p, jumlahProduk + 1);

            if (
                CariNamaKategori(
                    daftarKategori,
                    jumlahKategori,
                    GetIDKategori(p),
                    namaKategori
                )
            ) {

                cout << "Nama Kategori  : "
                     << namaKategori << endl;

            }
            else {

                cout << "Nama Kategori  : Tidak ditemukan"
                     << endl;

                kategoriTidakDitemukan++;
            }

            jumlahProduk++;

        }
        else {

            jumlahTidakValid++;
        }
    }

    cout << endl;
    cout << "========================================" << endl;
    cout << "HASIL INTEGRASI DATA" << endl;
    cout << "========================================" << endl;

    cout << "Jumlah kategori          : "
         << jumlahKategori << endl;

    cout << "Produk berhasil dibaca   : "
         << jumlahProduk << endl;

    cout << "Produk tidak valid       : "
         << jumlahTidakValid << endl;

    cout << "Kategori tidak ditemukan: "
         << kategoriTidakDitemukan << endl;

    fileProduk.close();

    return 0;
}
