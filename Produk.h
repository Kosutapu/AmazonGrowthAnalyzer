#ifndef PRODUK_H_INCLUDED
#define PRODUK_H_INCLUDED

#include <string>
#include <fstream>

using namespace std;

struct Produk {
    string asin;
    string namaProduk;
    string imgUrl;
    string productURL;

    double rating;
    long long jumlahUlasan;

    double harga;
    double hargaDaftar;

    int idKategori;
    bool isBestSeller;

    long long pembelianBulanan;
};

// Konstruktor
Produk MakeProduk();

// Selector
string GetASIN(const Produk &p);
string GetNamaProduk(const Produk &p);
double GetRating(const Produk &p);
long long GetJumlahUlasan(const Produk &p);
long long GetPembelianBulanan(const Produk &p);
int GetIDKategori(const Produk &p);

// Validator
bool IsValidProduk(const Produk &p);

// Pembacaan CSV
bool BacaHeaderProduk(ifstream &file);
bool BacaProdukCSV(ifstream &file, Produk &p);

// Menampilkan produk
void TampilProduk(const Produk &p, int nomor);

#endif