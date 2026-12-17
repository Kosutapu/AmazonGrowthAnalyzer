#ifndef MODELPERTUMBUHAN_H_INCLUDED
#define MODELPERTUMBUHAN_H_INCLUDED

#include "Produk.h"

// Definisi TYPE
struct ModelPertumbuhan {
    double bobotRating;
    double bobotUlasan;

    double q99Ulasan;
    double ambangViral;

    double pertumbuhanMin;
    double pertumbuhanMax;
};

// Konstruktor
ModelPertumbuhan MakeModel(
    double q99,
    double ambangViral
);

// Validator data analisis
bool LayakAnalisis(const Produk &p);

// Perhitungan popularitas
double HitungReviewScore(
    long long jumlahUlasan,
    const ModelPertumbuhan &m
);

double HitungPopularityScore(
    const Produk &p,
    const ModelPertumbuhan &m
);

// Identifikasi produk viral
bool IsProdukViral(
    const Produk &p,
    const ModelPertumbuhan &m
);

// Perhitungan pertumbuhan
double HitungGrowthRate(
    double skorPopularitas,
    const ModelPertumbuhan &m
);

// Proyeksi menggunakan empat algoritma
double ProyeksiNaiveIteratif(
    const Produk &p,
    const ModelPertumbuhan &m,
    int periode
);

double ProyeksiNaiveRekursif(
    const Produk &p,
    const ModelPertumbuhan &m,
    int periode
);

double ProyeksiFastIteratif(
    const Produk &p,
    const ModelPertumbuhan &m,
    int periode
);

double ProyeksiFastRekursif(
    const Produk &p,
    const ModelPertumbuhan &m,
    int periode
);

// Menghitung persentil
double HitungPersentil(
    double data[],
    int jumlah,
    double persentil
);

#endif