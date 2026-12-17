
# Amazon Growth Analyzer

Website analisis popularitas produk dan simulasi pertumbuhan
penjualan Amazon menggunakan algoritma perpangkatan.

## Tentang Proyek

Amazon Growth Analyzer merupakan aplikasi berbasis website
yang digunakan untuk menganalisis popularitas produk Amazon,
mengidentifikasi produk viral, serta memproyeksikan pertumbuhan
pembelian produk menggunakan model pertumbuhan eksponensial.

Proyek ini dikembangkan menggunakan bahasa C++ sebagai backend
dan HTML, CSS, serta JavaScript sebagai frontend.

## Teknologi

- C++17
- HTML5
- CSS3
- JavaScript
- CMake
- Ninja
- ExpressCpp
- nlohmann/json

## Fitur Utama

1. Dashboard: Ringkasan dataset dan statistik produk.
2. Products: Pencarian produk berdasarkan ASIN atau nama.
3. Sales Projection: Simulasi pertumbuhan pembelian produk.
4. Algorithms: Perbandingan empat implementasi algoritma.
5. Benchmark Analysis: Analisis waktu eksekusi dan speedup.

## Algoritma

Empat algoritma yang diimplementasikan:

- Naive Iteratif
- Naive Rekursif
- Fast Iteratif
- Fast Rekursif

## Struktur Folder

- bin/: File executable hasil kompilasi.
- build/: File hasil konfigurasi dan kompilasi CMake.
- Data/: Dataset produk dan kategori Amazon.
- docs/: Dokumentasi dan laporan proyek.
- web/: Frontend website.
- File .cpp dan .h: Source code aplikasi C++.

## Cara Menjalankan

Pastikan terminal berada di folder utama proyek.

Kompilasi:

    cmake --build build

Jalankan server:

    .\build\web_server.exe

Buka website melalui browser:

    http://localhost:3000

Untuk menghentikan server, tekan Ctrl + C pada terminal.

## Benchmark

Data benchmark disimpan pada:

- hasil_benchmark.csv
- hasil_benchmark_median.csv

Pengukuran menggunakan median dari tujuh pengulangan
eksperimen untuk setiap ukuran eksponen.

## Pengembang

Telkom University

Mata Kuliah: Analisis Kompleksitas Algoritma
