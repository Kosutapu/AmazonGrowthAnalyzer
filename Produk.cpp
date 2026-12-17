
#include "Produk.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <cmath>

// Jumlah kolom dataset produk
const int JUMLAH_KOLOM = 11;

// Menghapus spasi di awal dan akhir
string RapikanTeks(string teks) {

    size_t awal = teks.find_first_not_of(" \t\r\n");

    if (awal == string::npos) {
        return "";
    }

    size_t akhir = teks.find_last_not_of(" \t\r\n");

    return teks.substr(awal, akhir - awal + 1);
}

// Memisahkan baris CSV dengan memperhatikan tanda kutip
bool PisahkanCSV(
    const string &baris,
    string kolom[],
    int kapasitas,
    int &jumlahKolom
) {
    bool dalamKutip = false;
    string nilai = "";

    jumlahKolom = 0;

    for (size_t i = 0; i < baris.length(); i++) {

        char karakter = baris[i];

        if (karakter == '"') {

            if (
                dalamKutip &&
                i + 1 < baris.length() &&
                baris[i + 1] == '"'
            ) {
                nilai = nilai + '"';
                i++;
            }
            else {
                dalamKutip = !dalamKutip;
            }

        }
        else if (karakter == ',' && !dalamKutip) {

            if (jumlahKolom >= kapasitas) {
                return false;
            }

            kolom[jumlahKolom] = nilai;
            jumlahKolom++;

            nilai = "";

        }
        else {

            nilai = nilai + karakter;
        }
    }

    if (dalamKutip || jumlahKolom >= kapasitas) {
        return false;
    }

    kolom[jumlahKolom] = nilai;
    jumlahKolom++;

    return true;
}

// Mengubah teks menjadi double
bool KonversiDouble(string teks, double &hasil) {

    teks = RapikanTeks(teks);

    if (teks.empty()) {
        hasil = 0;
        return true;
    }

    try {
        size_t posisi;

        hasil = stod(teks, &posisi);

        return posisi == teks.length() && isfinite(hasil);
    }
    catch (...) {
        return false;
    }
}

// Mengubah teks menjadi long long
bool KonversiLong(string teks, long long &hasil) {

    teks = RapikanTeks(teks);

    if (teks.empty()) {
        hasil = 0;
        return true;
    }

    try {
        size_t posisi;

        hasil = stoll(teks, &posisi);

        return posisi == teks.length();
    }
    catch (...) {
        return false;
    }
}

// Mengubah teks menjadi integer
bool KonversiInteger(string teks, int &hasil) {

    long long nilai;

    if (!KonversiLong(teks, nilai)) {
        return false;
    }

    if (nilai < 0 || nilai > 2147483647) {
        return false;
    }

    hasil = (int) nilai;

    return true;
}

// Konstruktor
Produk MakeProduk() {

    Produk p;

    p.asin = "";
    p.namaProduk = "";
    p.imgUrl = "";
    p.productURL = "";

    p.rating = 0;
    p.jumlahUlasan = 0;

    p.harga = 0;
    p.hargaDaftar = 0;

    p.idKategori = 0;
    p.isBestSeller = false;

    p.pembelianBulanan = 0;

    return p;
}

// Selector
string GetASIN(const Produk &p) {
    return p.asin;
}

string GetNamaProduk(const Produk &p) {
    return p.namaProduk;
}

double GetRating(const Produk &p) {
    return p.rating;
}

long long GetJumlahUlasan(const Produk &p) {
    return p.jumlahUlasan;
}

long long GetPembelianBulanan(const Produk &p) {
    return p.pembelianBulanan;
}

int GetIDKategori(const Produk &p) {
    return p.idKategori;
}

// Validator
bool IsValidProduk(const Produk &p) {

    return
        !p.asin.empty() &&
        !p.namaProduk.empty() &&
        p.rating >= 0 &&
        p.rating <= 5 &&
        p.jumlahUlasan >= 0 &&
        p.harga >= 0 &&
        p.hargaDaftar >= 0 &&
        p.idKategori > 0 &&
        p.pembelianBulanan >= 0;
}

// Memeriksa header CSV
bool BacaHeaderProduk(ifstream &file) {

    string baris;
    string kolom[JUMLAH_KOLOM];

    int jumlahKolom;

    const string header[JUMLAH_KOLOM] = {
        "asin",
        "title",
        "imgUrl",
        "productURL",
        "stars",
        "reviews",
        "price",
        "listPrice",
        "category_id",
        "isBestSeller",
        "boughtInLastMonth"
    };

    if (!getline(file, baris)) {
        return false;
    }

    if (
        !baris.empty() &&
        baris[baris.length() - 1] == '\r'
    ) {
        baris.pop_back();
    }

    if (
        !PisahkanCSV(
            baris,
            kolom,
            JUMLAH_KOLOM,
            jumlahKolom
        )
    ) {
        return false;
    }

    if (jumlahKolom != JUMLAH_KOLOM) {
        return false;
    }

    for (int i = 0; i < JUMLAH_KOLOM; i++) {

        if (kolom[i] != header[i]) {
            return false;
        }
    }

    return true;
}

// Membaca satu produk dari CSV
bool BacaProdukCSV(ifstream &file, Produk &p) {

    string baris;
    string kolom[JUMLAH_KOLOM];

    int jumlahKolom;

    if (!getline(file, baris)) {
        return false;
    }

    if (
        !baris.empty() &&
        baris[baris.length() - 1] == '\r'
    ) {
        baris.pop_back();
    }

    if (
        !PisahkanCSV(
            baris,
            kolom,
            JUMLAH_KOLOM,
            jumlahKolom
        )
    ) {
        return false;
    }

    if (jumlahKolom != JUMLAH_KOLOM) {
        return false;
    }

    Produk sementara = MakeProduk();

    sementara.asin = kolom[0];
    sementara.namaProduk = kolom[1];
    sementara.imgUrl = kolom[2];
    sementara.productURL = kolom[3];

    if (!KonversiDouble(kolom[4], sementara.rating)) {
        return false;
    }

    if (!KonversiLong(kolom[5], sementara.jumlahUlasan)) {
        return false;
    }

    if (!KonversiDouble(kolom[6], sementara.harga)) {
        return false;
    }

    if (!KonversiDouble(kolom[7], sementara.hargaDaftar)) {
        return false;
    }

    if (!KonversiInteger(kolom[8], sementara.idKategori)) {
        return false;
    }

    string status = kolom[9];

    if (status == "True" || status == "true") {
        sementara.isBestSeller = true;
    }
    else if (status == "False" || status == "false") {
        sementara.isBestSeller = false;
    }
    else {
        return false;
    }

    if (
        !KonversiLong(
            kolom[10],
            sementara.pembelianBulanan
        )
    ) {
        return false;
    }

    p = sementara;

    return true;
}

// Menampilkan data produk
void TampilProduk(const Produk &p, int nomor) {

    cout << endl;
    cout << "========================================" << endl;
    cout << "Produk ke-" << nomor << endl;
    cout << "========================================" << endl;

    cout << "ASIN           : " << GetASIN(p) << endl;

    cout << "Nama Produk    : ";

    if (GetNamaProduk(p).length() > 85) {
        cout << GetNamaProduk(p).substr(0, 82) << "...";
    }
    else {
        cout << GetNamaProduk(p);
    }

    cout << endl;

    cout << "Rating         : "
         << fixed << setprecision(1)
         << GetRating(p) << endl;

    cout << "Jumlah Ulasan  : "
         << GetJumlahUlasan(p) << endl;

    cout << "Harga          : "
         << setprecision(2)
         << p.harga << endl;

    cout << "ID Kategori    : "
         << GetIDKategori(p) << endl;

    cout << "Bestseller     : "
         << (p.isBestSeller ? "Ya" : "Tidak") << endl;

    cout << "Pembelian/Bln  : "
         << GetPembelianBulanan(p) << endl;
}
