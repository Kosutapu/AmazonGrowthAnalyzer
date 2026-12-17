
#ifndef DASHBOARD_H_INCLUDED
#define DASHBOARD_H_INCLUDED

// Tipe data statistik dashboard
struct StatistikDashboard {
    long long totalProduk;
    int produkLayak;
    long long produkViral;

    int jumlahKategori;

    double q99Ulasan;
    double ambangViral;
};

// Konstruktor
StatistikDashboard MakeStatistikDashboard();

// Menghitung statistik dari dataset
bool HitungStatistikDashboard(
    StatistikDashboard &statistik
);

#endif
