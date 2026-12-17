
#include "ModelPertumbuhan.h"
#include "Pangkat.h"

#include <cmath>

// Konstruktor
ModelPertumbuhan MakeModel(
    double q99,
    double ambangViral
) {
    ModelPertumbuhan m;

    m.bobotRating = 0.4;
    m.bobotUlasan = 0.6;

    m.q99Ulasan = q99;
    m.ambangViral = ambangViral;

    m.pertumbuhanMin = 0.01;
    m.pertumbuhanMax = 0.10;

    return m;
}

// Memeriksa kelayakan produk
bool LayakAnalisis(const Produk &p) {

    return
        IsValidProduk(p) &&
        p.rating > 0 &&
        p.jumlahUlasan > 0 &&
        p.pembelianBulanan > 0;
}

// Menghitung Review Score
double HitungReviewScore(
    long long jumlahUlasan,
    const ModelPertumbuhan &m
) {
    double skor;

    if (jumlahUlasan <= 0 || m.q99Ulasan <= 0) {
        return 0;
    }

    skor = log1p((double) jumlahUlasan)
           / log1p(m.q99Ulasan);

    if (skor > 1) {
        skor = 1;
    }

    return skor;
}

// Menghitung Popularity Score
double HitungPopularityScore(
    const Produk &p,
    const ModelPertumbuhan &m
) {
    double ratingScore;
    double reviewScore;

    ratingScore = p.rating / 5.0;

    reviewScore = HitungReviewScore(
        p.jumlahUlasan,
        m
    );

    return
        (m.bobotRating * ratingScore) +
        (m.bobotUlasan * reviewScore);
}

// Memeriksa produk viral
bool IsProdukViral(
    const Produk &p,
    const ModelPertumbuhan &m
) {
    if (!LayakAnalisis(p)) {
        return false;
    }

    return HitungPopularityScore(p, m)
           >= m.ambangViral;
}

// Menghitung Growth Rate
double HitungGrowthRate(
    double skorPopularitas,
    const ModelPertumbuhan &m
) {
    return m.pertumbuhanMin +
        skorPopularitas *
        (m.pertumbuhanMax - m.pertumbuhanMin);
}

// Proyeksi Naive Iteratif
double ProyeksiNaiveIteratif(
    const Produk &p,
    const ModelPertumbuhan &m,
    int periode
) {
    if (periode < 0) {
        return 0;
    }

    double skor = HitungPopularityScore(p, m);
    double pertumbuhan = HitungGrowthRate(skor, m);

    Pangkat pangkat = MakePangkat(
        1.0 + pertumbuhan,
        periode
    );

    return p.pembelianBulanan * NaiveIteratif(pangkat);
}

// Proyeksi Naive Rekursif
double ProyeksiNaiveRekursif(
    const Produk &p,
    const ModelPertumbuhan &m,
    int periode
) {
    if (periode < 0) {
        return 0;
    }

    double skor = HitungPopularityScore(p, m);
    double pertumbuhan = HitungGrowthRate(skor, m);

    Pangkat pangkat = MakePangkat(
        1.0 + pertumbuhan,
        periode
    );

    return p.pembelianBulanan * NaiveRekursif(pangkat);
}

// Proyeksi Fast Iteratif
double ProyeksiFastIteratif(
    const Produk &p,
    const ModelPertumbuhan &m,
    int periode
) {
    if (periode < 0) {
        return 0;
    }

    double skor = HitungPopularityScore(p, m);
    double pertumbuhan = HitungGrowthRate(skor, m);

    Pangkat pangkat = MakePangkat(
        1.0 + pertumbuhan,
        periode
    );

    return p.pembelianBulanan * FastIteratif(pangkat);
}

// Proyeksi Fast Rekursif
double ProyeksiFastRekursif(
    const Produk &p,
    const ModelPertumbuhan &m,
    int periode
) {
    if (periode < 0) {
        return 0;
    }

    double skor = HitungPopularityScore(p, m);
    double pertumbuhan = HitungGrowthRate(skor, m);

    Pangkat pangkat = MakePangkat(
        1.0 + pertumbuhan,
        periode
    );

    return p.pembelianBulanan * FastRekursif(pangkat);
}

// Menghitung persentil dengan interpolasi linear
double HitungPersentil(
    double data[],
    int jumlah,
    double persentil
) {
    if (jumlah <= 0 || persentil < 0 || persentil > 100) {
        return 0;
    }

    double posisi;
    int indeksBawah;
    int indeksAtas;

    posisi = (persentil / 100.0) * (jumlah - 1);

    indeksBawah = (int) floor(posisi);
    indeksAtas = (int) ceil(posisi);

    return data[indeksBawah] +
        (posisi - indeksBawah) *
        (data[indeksAtas] - data[indeksBawah]);
}
