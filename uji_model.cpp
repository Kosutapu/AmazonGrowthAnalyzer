
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <new>

#include "Produk.h"
#include "ModelPertumbuhan.h"

using namespace std;

// Membuka dataset dan memeriksa header
bool BukaDataset(ifstream &file) {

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

int main() {

    const int KAPASITAS_DATA = 1500000;
    const int JUMLAH_CONTOH = 10;

    double *data = new (nothrow) double[KAPASITAS_DATA];

    if (data == NULL) {
        cout << "Gagal mengalokasikan memori!" << endl;
        return 1;
    }

    ifstream fileProduk;
    Produk p;

    int jumlahKandidat = 0;
    int jumlahSkor = 0;
    int jumlahContoh = 0;

    long long jumlahBaris = 0;
    long long jumlahViral = 0;

    double q99;
    double q90;

    cout << "========================================" << endl;
    cout << "       AMAZON GROWTH ANALYZER" << endl;
    cout << "          MODEL PERTUMBUHAN" << endl;
    cout << "========================================" << endl;

    // =====================================
    // TAHAP 1: MENGHITUNG Q99
    // =====================================

    cout << endl;
    cout << "Tahap 1: Mengumpulkan jumlah ulasan..." << endl;

    if (!BukaDataset(fileProduk)) {

        cout << "Gagal membuka dataset!" << endl;

        delete[] data;

        return 1;
    }

    while (BacaProdukCSV(fileProduk, p)) {

        jumlahBaris++;

        if (LayakAnalisis(p)) {

            if (jumlahKandidat >= KAPASITAS_DATA) {

                cout << "Kapasitas data terlampaui!" << endl;

                fileProduk.close();
                delete[] data;

                return 1;
            }

            data[jumlahKandidat] =
                (double) GetJumlahUlasan(p);

            jumlahKandidat++;
        }
    }

    if (!fileProduk.eof()) {

        cout << "Terjadi kesalahan saat membaca dataset!" << endl;

        fileProduk.close();
        delete[] data;

        return 1;
    }

    fileProduk.close();

    if (jumlahKandidat == 0) {

        cout << "Tidak ada produk yang memenuhi kriteria!" << endl;

        delete[] data;

        return 1;
    }

    sort(data, data + jumlahKandidat);

    q99 = HitungPersentil(
        data,
        jumlahKandidat,
        99
    );

    cout << "Total baris dibaca : "
         << jumlahBaris << endl;

    cout << "Produk layak analisis : "
         << jumlahKandidat << endl;

    cout << "Persentil Q99 : "
         << fixed << setprecision(6)
         << q99 << endl;

    // =====================================
    // TAHAP 2: MENGHITUNG Q90
    // =====================================

    cout << endl;
    cout << "Tahap 2: Menghitung Popularity Score..." << endl;

    ModelPertumbuhan modelAwal = MakeModel(q99, 0);

    if (!BukaDataset(fileProduk)) {

        cout << "Gagal membuka dataset kedua!" << endl;

        delete[] data;

        return 1;
    }

    jumlahSkor = 0;

    while (BacaProdukCSV(fileProduk, p)) {

        if (LayakAnalisis(p)) {

            data[jumlahSkor] = HitungPopularityScore(
                p,
                modelAwal
            );

            jumlahSkor++;
        }
    }

    if (!fileProduk.eof() || jumlahSkor != jumlahKandidat) {

        cout << "Pembacaan kedua tidak konsisten!" << endl;

        fileProduk.close();
        delete[] data;

        return 1;
    }

    fileProduk.close();

    sort(data, data + jumlahSkor);

    q90 = HitungPersentil(
        data,
        jumlahSkor,
        90
    );

    ModelPertumbuhan model = MakeModel(q99, q90);

    cout << "Persentil Q90 : "
         << fixed << setprecision(8)
         << q90 << endl;

    // =====================================
    // TAHAP 3: MENGIDENTIFIKASI PRODUK VIRAL
    // =====================================

    cout << endl;
    cout << "Tahap 3: Mengidentifikasi produk viral..." << endl;

    if (!BukaDataset(fileProduk)) {

        cout << "Gagal membuka dataset ketiga!" << endl;

        delete[] data;

        return 1;
    }

    cout << endl;
    cout << "10 CONTOH PRODUK VIRAL" << endl;
    cout << "========================================" << endl;

    while (BacaProdukCSV(fileProduk, p)) {

        if (IsProdukViral(p, model)) {

            jumlahViral++;

            if (jumlahContoh < JUMLAH_CONTOH) {

                double popularitas;
                double growthRate;

                double naiveIteratif;
                double naiveRekursif;
                double fastIteratif;
                double fastRekursif;

                double toleransi;
                bool hasilSama;

                popularitas = HitungPopularityScore(
                    p,
                    model
                );

                growthRate = HitungGrowthRate(
                    popularitas,
                    model
                );

                // Menghitung proyeksi dengan empat algoritma

                naiveIteratif = ProyeksiNaiveIteratif(
                    p, model, 12
                );

                naiveRekursif = ProyeksiNaiveRekursif(
                    p, model, 12
                );

                fastIteratif = ProyeksiFastIteratif(
                    p, model, 12
                );

                fastRekursif = ProyeksiFastRekursif(
                    p, model, 12
                );

                // Memeriksa kesamaan hasil

                toleransi = 0.000000001 *
                    max(1.0, fabs(naiveIteratif));

                hasilSama =
                    fabs(naiveIteratif - naiveRekursif) <= toleransi &&
                    fabs(naiveIteratif - fastIteratif) <= toleransi &&
                    fabs(naiveIteratif - fastRekursif) <= toleransi;

                // Menampilkan informasi produk

                cout << endl;
                cout << "========================================" << endl;
                cout << "Produk ke-" << jumlahContoh + 1 << endl;
                cout << "========================================" << endl;

                cout << "Nama Produk : "
                     << GetNamaProduk(p) << endl;

                cout << "Rating      : "
                     << GetRating(p) << endl;

                cout << "Reviews     : "
                     << GetJumlahUlasan(p) << endl;

                cout << "Pembelian   : "
                     << GetPembelianBulanan(p) << endl;

                cout << "Popularity  : "
                     << popularitas << endl;

                cout << "Growth Rate : "
                     << growthRate * 100 << "%" << endl;

                cout << endl;
                cout << "PROYEKSI PEMBELIAN 12 BULAN" << endl;
                cout << "----------------------------------------" << endl;

                cout << "Naive Iteratif : "
                     << naiveIteratif << endl;

                cout << "Naive Rekursif : "
                     << naiveRekursif << endl;

                cout << "Fast Iteratif  : "
                     << fastIteratif << endl;

                cout << "Fast Rekursif  : "
                     << fastRekursif << endl;

                if (hasilSama) {
                    cout << "Validasi algoritma : BERHASIL" << endl;
                }
                else {
                    cout << "Validasi algoritma : GAGAL" << endl;
                }

                jumlahContoh++;
            }
        }
    }

    if (!fileProduk.eof()) {

        cout << "Terjadi kesalahan pada pembacaan ketiga!" << endl;

        fileProduk.close();
        delete[] data;

        return 1;
    }

    fileProduk.close();

    // =====================================
    // HASIL AKHIR
    // =====================================

    cout << endl;
    cout << "========================================" << endl;
    cout << "HASIL ANALISIS DATASET" << endl;
    cout << "========================================" << endl;

    cout << "Total baris dataset : "
         << jumlahBaris << endl;

    cout << "Produk layak analisis : "
         << jumlahKandidat << endl;

    cout << "Persentil Q99 : "
         << q99 << endl;

    cout << "Persentil Q90 : "
         << q90 << endl;

    cout << "Jumlah produk viral : "
         << jumlahViral << endl;

    cout << "Produk contoh ditampilkan : "
         << jumlahContoh << endl;

    cout << "Bobot rating : 40%" << endl;
    cout << "Bobot ulasan : 60%" << endl;

    cout << "Pertumbuhan minimum : 1%" << endl;
    cout << "Pertumbuhan maksimum : 10%" << endl;

    cout << "========================================" << endl;

    delete[] data;

    cout << "Analisis berhasil diselesaikan!" << endl;

    return 0;
}
