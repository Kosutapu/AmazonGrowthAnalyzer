#include "Kategori.h"
#include <iostream>

// Memisahkan dua kolom CSV
bool PisahkanKategori(
    const string &baris,
    string hasil[],
    int &jumlah
) {
    bool dalamKutip = false;
    string nilai = "";

    jumlah = 0;

    for (int i = 0; i < (int)baris.length(); i++) {

        char karakter = baris[i];

        if (karakter == '"') {

            if (
                dalamKutip &&
                i + 1 < (int)baris.length() &&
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

            if (jumlah >= 1) {
                return false;
            }

            hasil[jumlah] = nilai;
            jumlah++;
            nilai = "";
        }
        else {
            nilai = nilai + karakter;
        }
    }

    if (dalamKutip || jumlah != 1) {
        return false;
    }

    hasil[jumlah] = nilai;
    jumlah++;

    return true;
}

// Konstruktor
Kategori MakeKategori() {

    Kategori k;

    k.id = 0;
    k.namaKategori = "";

    return k;
}

// Selector
int GetIDKategori(const Kategori &k) {
    return k.id;
}

string GetNamaKategori(const Kategori &k) {
    return k.namaKategori;
}

// Validator
bool IsValidKategori(const Kategori &k) {

    return k.id > 0 && !k.namaKategori.empty();
}

// Membaca header
bool BacaHeaderKategori(ifstream &file) {

    string header;

    if (!getline(file, header)) {
        return false;
    }

    if (!header.empty() && header.back() == '\r') {
        header.pop_back();
    }

    return header == "id,category_name";
}

// Membaca satu kategori
bool BacaKategoriCSV(ifstream &file, Kategori &k) {

    string baris;
    string kolom[2];

    int jumlahKolom;
    int id;

    if (!getline(file, baris)) {
        return false;
    }

    if (!baris.empty() && baris.back() == '\r') {
        baris.pop_back();
    }

    if (
        !PisahkanKategori(
            baris,
            kolom,
            jumlahKolom
        )
    ) {
        return false;
    }

    try {

        size_t posisi;

        id = stoi(kolom[0], &posisi);

        if (posisi != kolom[0].length()) {
            return false;
        }

    }
    catch (...) {
        return false;
    }

    Kategori sementara = MakeKategori();

    sementara.id = id;
    sementara.namaKategori = kolom[1];

    k = sementara;

    return IsValidKategori(k);
}

// Mencari nama kategori berdasarkan ID
bool CariNamaKategori(
    const Kategori daftar[],
    int jumlah,
    int id,
    string &nama
) {

    for (int i = 0; i < jumlah; i++) {

        if (GetIDKategori(daftar[i]) == id) {

            nama = GetNamaKategori(daftar[i]);

            return true;
        }
    }

    return false;
}