
#include "Dashboard.h"
#include "Produk.h"
#include "Kategori.h"
#include "ModelPertumbuhan.h"

#include <fstream>
#include <algorithm>
#include <new>

using namespace std;

const int KAPASITAS_DATA_DASHBOARD = 1500000;

// Konstruktor
StatistikDashboard MakeStatistikDashboard() {

    StatistikDashboard s;

    s.totalProduk = 0;
    s.produkLayak = 0;
    s.produkViral = 0;

    s.jumlahKategori = 0;

    s.q99Ulasan = 0;
    s.ambangViral = 0;

    return s;
}

// Membuka dataset produk
bool BukaDatasetDashboard(ifstream &file) {

    file.open("Data/amazon_products.csv");

    if (!file.is_open()) {
        return false;
    }

    if (!BacaHeaderProduk(file)) {
        file.close();
        return false;
    }

    return true;
}

// Menghitung jumlah kategori
bool HitungJumlahKategoriDashboard(int &jumlah) {

    ifstream file;
    Kategori k;

    jumlah = 0;

    file.open("Data/amazon_categories.csv");

    if (!file.is_open()) {
        return false;
    }

    if (!BacaHeaderKategori(file)) {
        file.close();
        return false;
    }

    while (BacaKategoriCSV(file, k)) {

        if (IsValidKategori(k)) {
            jumlah++;
        }
    }

    bool berhasil = file.eof();

    file.close();

    return berhasil;
}

// Menghitung seluruh statistik dashboard
bool HitungStatistikDashboard(
    StatistikDashboard &statistik
) {

    statistik = MakeStatistikDashboard();

    if (!HitungJumlahKategoriDashboard(
        statistik.jumlahKategori
    )) {
        return false;
    }

    double *data = new (nothrow)
        double[KAPASITAS_DATA_DASHBOARD];

    if (data == NULL) {
        return false;
    }

    ifstream file;
    Produk p;

    int jumlahData = 0;

    // =====================================
    // TAHAP 1: MENGHITUNG Q99
    // =====================================

    if (!BukaDatasetDashboard(file)) {
        delete[] data;
        return false;
    }

    while (BacaProdukCSV(file, p)) {

        statistik.totalProduk++;

        if (LayakAnalisis(p)) {

            if (jumlahData >= KAPASITAS_DATA_DASHBOARD) {

                file.close();
                delete[] data;

                return false;
            }

            data[jumlahData] =
                (double) GetJumlahUlasan(p);

            jumlahData++;
            statistik.produkLayak++;
        }
    }

    if (!file.eof() || statistik.produkLayak == 0) {

        file.close();
        delete[] data;

        return false;
    }

    file.close();

    sort(data, data + jumlahData);

    statistik.q99Ulasan = HitungPersentil(
        data,
        jumlahData,
        99
    );

    // =====================================
    // TAHAP 2: MENGHITUNG Q90
    // =====================================

    ModelPertumbuhan modelAwal = MakeModel(
        statistik.q99Ulasan,
        0
    );

    if (!BukaDatasetDashboard(file)) {
        delete[] data;
        return false;
    }

    int jumlahSkor = 0;

    while (BacaProdukCSV(file, p)) {

        if (LayakAnalisis(p)) {

            if (jumlahSkor >= statistik.produkLayak) {

                file.close();
                delete[] data;

                return false;
            }

            data[jumlahSkor] = HitungPopularityScore(
                p,
                modelAwal
            );

            jumlahSkor++;
        }
    }

    if (
        !file.eof() ||
        jumlahSkor != statistik.produkLayak
    ) {

        file.close();
        delete[] data;

        return false;
    }

    file.close();

    sort(data, data + jumlahSkor);

    statistik.ambangViral = HitungPersentil(
        data,
        jumlahSkor,
        90
    );

    ModelPertumbuhan model = MakeModel(
        statistik.q99Ulasan,
        statistik.ambangViral
    );

    delete[] data;

    // =====================================
    // TAHAP 3: MENGHITUNG PRODUK VIRAL
    // =====================================

    if (!BukaDatasetDashboard(file)) {
        return false;
    }

    while (BacaProdukCSV(file, p)) {

        if (IsProdukViral(p, model)) {
            statistik.produkViral++;
        }
    }

    bool berhasil = file.eof();

    file.close();

    return berhasil;
}
