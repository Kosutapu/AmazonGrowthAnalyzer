
#include <iostream>
#include <iomanip>
#include <fstream>
#include <chrono>
#include <algorithm>
#include <string>
#include "Pangkat.h"

using namespace std;
using namespace chrono;

// Variabel untuk menjaga hasil perhitungan tetap digunakan
volatile double hasilBenchmark = 0.0;

// Mengukur waktu satu sampel
double UkurWaktuNanodetik(
    double (*fungsi)(Pangkat),
    Pangkat p
) {
    const int BATCH = 256;
    const long long TARGET_WAKTU = 5000000;

    double hasilBatch;
    double checksum;

    long long jumlahPemanggilan;

    steady_clock::time_point waktuMulai;
    steady_clock::time_point waktuSelesai;

    hasilBatch = 0;
    checksum = 0;
    jumlahPemanggilan = 0;

    waktuMulai = steady_clock::now();

    do {
        for (int i = 0; i < BATCH; i++) {
            hasilBatch = fungsi(p);
        }

        checksum = checksum + hasilBatch;
        jumlahPemanggilan = jumlahPemanggilan + BATCH;

        waktuSelesai = steady_clock::now();

    } while (
        duration_cast<nanoseconds>(
            waktuSelesai - waktuMulai
        ).count() < TARGET_WAKTU
    );

    long long totalWaktu = duration_cast<nanoseconds>(
        waktuSelesai - waktuMulai
    ).count();

    hasilBenchmark = checksum;

    return (double) totalWaktu / jumlahPemanggilan;
}

// Melakukan pemanasan algoritma
void Pemanasan(
    double (*fungsi)(Pangkat),
    Pangkat p
) {
    double checksum;
    double hasil;

    checksum = 0;

    for (int i = 0; i < 20; i++) {
        hasil = fungsi(p);
        checksum = checksum + hasil;
    }

    hasilBenchmark = checksum;
}

// Menghitung median
double HitungMedian(double data[], int jumlah) {
    double dataUrut[7];

    for (int i = 0; i < jumlah; i++) {
        dataUrut[i] = data[i];
    }

    sort(dataUrut, dataUrut + jumlah);

    return dataUrut[jumlah / 2];
}

int main() {

    const int JUMLAH_UKURAN = 9;
    const int JUMLAH_ALGORITMA = 4;
    const int JUMLAH_ULANGAN = 7;

    const double BASIS_BENCHMARK = 1.000001;

    int ukuranEksponen[JUMLAH_UKURAN] = {
        1, 10, 20, 50, 100,
        500, 1000, 5000, 10000
    };

    const char* namaAlgoritma[JUMLAH_ALGORITMA] = {
        "Naive Iteratif",
        "Naive Rekursif",
        "Fast Iteratif",
        "Fast Rekursif"
    };

    double (*fungsiAlgoritma[JUMLAH_ALGORITMA])(Pangkat) = {
        NaiveIteratif,
        NaiveRekursif,
        FastIteratif,
        FastRekursif
    };

    double sampel[JUMLAH_ALGORITMA][JUMLAH_ULANGAN];
    double medianWaktu[JUMLAH_ALGORITMA];

    ofstream fileHasil("hasil_benchmark_median.csv");

    if (!fileHasil.is_open()) {
        cout << "Gagal membuat file CSV!" << endl;
        return 1;
    }

    fileHasil << "Eksponen,"
              << "NaiveIteratif_ns,"
              << "NaiveRekursif_ns,"
              << "FastIteratif_ns,"
              << "FastRekursif_ns"
              << endl;

    cout << "============================================" << endl;
    cout << "       AMAZON GROWTH ANALYZER" << endl;
    cout << "          BENCHMARK MEDIAN" << endl;
    cout << "============================================" << endl;

    cout << "Basis benchmark : " << BASIS_BENCHMARK << endl;
    cout << "Jumlah ulangan  : " << JUMLAH_ULANGAN << endl;
    cout << "Durasi sampel   : minimal 5 ms" << endl;

    cout << endl;

    for (int i = 0; i < JUMLAH_UKURAN; i++) {

        Pangkat p;

        p = MakePangkat(
            BASIS_BENCHMARK,
            ukuranEksponen[i]
        );

        // Warm-up keempat algoritma
        for (int j = 0; j < JUMLAH_ALGORITMA; j++) {
            Pemanasan(fungsiAlgoritma[j], p);
        }

        // Pengukuran tujuh kali
        // Urutan algoritma dirotasi setiap ulangan
        for (int k = 0; k < JUMLAH_ULANGAN; k++) {

            for (int j = 0; j < JUMLAH_ALGORITMA; j++) {

                int indeks = (j + k) % JUMLAH_ALGORITMA;

                sampel[indeks][k] = UkurWaktuNanodetik(
                    fungsiAlgoritma[indeks],
                    p
                );
            }
        }

        // Menghitung median setiap algoritma
        for (int j = 0; j < JUMLAH_ALGORITMA; j++) {

            medianWaktu[j] = HitungMedian(
                sampel[j],
                JUMLAH_ULANGAN
            );
        }

        // Menampilkan hasil ke terminal
        cout << "Eksponen : " << ukuranEksponen[i] << endl;

        for (int j = 0; j < JUMLAH_ALGORITMA; j++) {

            cout << left << setw(20)
                 << namaAlgoritma[j];

            cout << fixed << setprecision(3)
                 << medianWaktu[j] << " ns" << endl;
        }

        cout << "--------------------------------------------" << endl;

        // Menyimpan hasil ke CSV
        fileHasil << ukuranEksponen[i];

        for (int j = 0; j < JUMLAH_ALGORITMA; j++) {
            fileHasil << ","
                      << fixed << setprecision(3)
                      << medianWaktu[j];
        }

        fileHasil << endl;
    }

    fileHasil.close();

    cout << endl;
    cout << "Benchmark berhasil diselesaikan!" << endl;
    cout << "Hasil disimpan pada hasil_benchmark_median.csv"
         << endl;

    return 0;
}
