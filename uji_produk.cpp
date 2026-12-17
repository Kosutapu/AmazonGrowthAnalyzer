#include <iostream>
#include <fstream>
#include "Produk.h"

using namespace std;

int main() {

    ifstream fileProduk;

    Produk p;

    int jumlahDitampilkan = 0;
    int jumlahTidakValid = 0;

    fileProduk.open("Data/amazon_products.csv");

    if (!fileProduk.is_open()) {

        cout << "Gagal membuka file dataset!" << endl;

        cout << "Pastikan file berada di folder Data."
             << endl;

        return 1;
    }

    cout << "========================================" << endl;
    cout << "       AMAZON PRODUCT DATA READER" << endl;
    cout << "========================================" << endl;

    if (!BacaHeaderProduk(fileProduk)) {

        cout << "Header CSV tidak sesuai!" << endl;

        fileProduk.close();

        return 1;
    }

    cout << "Header CSV berhasil diperiksa." << endl;

    cout << "Membaca 20 produk pertama..." << endl;

    while (
        jumlahDitampilkan < 20 &&
        BacaProdukCSV(fileProduk, p)
    ) {

        if (IsValidProduk(p)) {

            TampilProduk(p, jumlahDitampilkan + 1);

            jumlahDitampilkan++;

        }
        else {

            jumlahTidakValid++;
        }
    }

    cout << endl;
    cout << "========================================" << endl;
    cout << "HASIL PEMBACAAN DATA" << endl;
    cout << "========================================" << endl;

    cout << "Produk ditampilkan : "
         << jumlahDitampilkan << endl;

    cout << "Produk tidak valid : "
         << jumlahTidakValid << endl;

    fileProduk.close();

    return 0;
}