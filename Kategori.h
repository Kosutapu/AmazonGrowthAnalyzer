#ifndef KATEGORI_H_INCLUDED
#define KATEGORI_H_INCLUDED

#include <string>
#include <fstream>

using namespace std;

const int MAX_KATEGORI = 300;

struct Kategori {
    int id;
    string namaKategori;
};

// Konstruktor
Kategori MakeKategori();

// Selector
int GetIDKategori(const Kategori &k);
string GetNamaKategori(const Kategori &k);

// Validator
bool IsValidKategori(const Kategori &k);

// Pembacaan CSV
bool BacaHeaderKategori(ifstream &file);
bool BacaKategoriCSV(ifstream &file, Kategori &k);

// Searching
bool CariNamaKategori(
    const Kategori daftar[],
    int jumlah,
    int id,
    string &nama
);

#endif