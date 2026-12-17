
#include <iostream>
#include <memory>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <cstdlib>

#include <nlohmann/json.hpp>

#include "expresscpp/expresscpp.hpp"
#include "expresscpp/middleware/serve_static_provider.hpp"

#include "Dashboard.h"
#include "Produk.h"
#include "Kategori.h"
#include "ModelPertumbuhan.h"

using namespace std;
using namespace expresscpp;

using json = nlohmann::json;

const int MAKS_HASIL_PENCARIAN = 20;
const int MAKS_PERIODE_PROYEKSI = 120;


// =========================================
// 1. MEMBUKA DATASET PRODUK
// =========================================

bool BukaDatasetProduk(ifstream &file) {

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


// =========================================
// 2. MEMUAT SELURUH KATEGORI
// =========================================

bool MuatKategori(
    Kategori daftarKategori[],
    int &jumlahKategori
) {

    ifstream file;
    Kategori k;

    jumlahKategori = 0;

    file.open("Data/amazon_categories.csv");

    if (!file.is_open()) {
        return false;
    }

    if (!BacaHeaderKategori(file)) {

        file.close();

        return false;
    }

    while (
        jumlahKategori < MAX_KATEGORI &&
        BacaKategoriCSV(file, k)
    ) {

        if (IsValidKategori(k)) {

            daftarKategori[jumlahKategori] = k;

            jumlahKategori++;
        }
    }

    bool berhasil =
        file.eof() && jumlahKategori > 0;

    file.close();

    return berhasil;
}


// =========================================
// 3. MENGUBAH TEKS MENJADI HURUF KECIL
// =========================================

string HurufKecil(string teks) {

    for (int i = 0; i < (int)teks.length(); i++) {

        teks[i] = (char)tolower(
            (unsigned char)teks[i]
        );
    }

    return teks;
}


// =========================================
// 4. MENGHAPUS SPASI PADA CSV
// =========================================

string TrimTeks(string teks) {

    size_t awal = teks.find_first_not_of(" \t\r\n");

    if (awal == string::npos) {
        return "";
    }

    size_t akhir = teks.find_last_not_of(" \t\r\n");

    return teks.substr(
        awal,
        akhir - awal + 1
    );
}


// =========================================
// 5. MENCARI PRODUK BERDASARKAN ASIN
// =========================================

bool CariProdukBerdasarkanASIN(
    const string &asin,
    Produk &hasil
) {

    ifstream file;
    Produk p;

    if (!BukaDatasetProduk(file)) {
        return false;
    }

    string asinDicari = HurufKecil(asin);

    while (BacaProdukCSV(file, p)) {

        string asinProduk = HurufKecil(
            GetASIN(p)
        );

        if (asinProduk == asinDicari) {

            hasil = p;

            file.close();

            return true;
        }
    }

    file.close();

    return false;
}


// =========================================
// 6. API PENCARIAN PRODUK
// =========================================

json CariProdukDataset(
    const string &kataKunci,
    const ModelPertumbuhan &model,
    const Kategori daftarKategori[],
    int jumlahKategori
) {

    json hasil;

    hasil["query"] = kataKunci;
    hasil["count"] = 0;
    hasil["results"] = json::array();

    ifstream file;
    Produk p;

    if (!BukaDatasetProduk(file)) {

        hasil["error"] =
            "Gagal membuka dataset produk.";

        return hasil;
    }

    string pencarian = HurufKecil(kataKunci);

    while (BacaProdukCSV(file, p)) {

        string asin = HurufKecil(
            GetASIN(p)
        );

        string nama = HurufKecil(
            GetNamaProduk(p)
        );

        bool cocok =
            asin == pencarian ||
            nama.find(pencarian) != string::npos;

        if (cocok) {

            json produk;

            string namaKategori = "Tidak ditemukan";

            CariNamaKategori(
                daftarKategori,
                jumlahKategori,
                GetIDKategori(p),
                namaKategori
            );

            bool layak = LayakAnalisis(p);

            double popularitas = 0;
            double growthRate = 0;

            bool viral = false;

            if (layak) {

                popularitas = HitungPopularityScore(
                    p,
                    model
                );

                growthRate = HitungGrowthRate(
                    popularitas,
                    model
                );

                viral = IsProdukViral(
                    p,
                    model
                );
            }

            produk["asin"] = GetASIN(p);

            produk["title"] = GetNamaProduk(p);

            produk["rating"] = GetRating(p);

            produk["reviews"] = GetJumlahUlasan(p);

            produk["price"] = p.harga;

            produk["listPrice"] = p.hargaDaftar;

            produk["categoryId"] = GetIDKategori(p);

            produk["categoryName"] = namaKategori;

            produk["isBestSeller"] = p.isBestSeller;

            produk["boughtInLastMonth"] =
                GetPembelianBulanan(p);

            produk["eligible"] = layak;

            produk["isViral"] = viral;

            if (layak) {

                produk["popularityScore"] = popularitas;

                produk["growthRate"] = growthRate;

            }
            else {

                produk["popularityScore"] = nullptr;

                produk["growthRate"] = nullptr;
            }

            hasil["results"].push_back(produk);

            if (
                hasil["results"].size() >=
                MAKS_HASIL_PENCARIAN
            ) {
                break;
            }

            if (asin == pencarian) {
                break;
            }
        }
    }

    file.close();

    hasil["count"] = hasil["results"].size();

    return hasil;
}


// =========================================
// 7. MENGHITUNG PROYEKSI EMPAT ALGORITMA
// =========================================

json HitungProyeksiEmpatAlgoritma(
    const Produk &p,
    const ModelPertumbuhan &model,
    int periode,
    const string &algoritma
) {

    json hasil;

    double popularitas = HitungPopularityScore(
        p,
        model
    );

    double growthRate = HitungGrowthRate(
        popularitas,
        model
    );

    double naiveIteratif = 0;
    double naiveRekursif = 0;
    double fastIteratif = 0;
    double fastRekursif = 0;

    json dataBulanan = json::array();

    // Menghitung proyeksi setiap bulan
    for (int bulan = 0; bulan <= periode; bulan++) {

        naiveIteratif = ProyeksiNaiveIteratif(
            p,
            model,
            bulan
        );

        naiveRekursif = ProyeksiNaiveRekursif(
            p,
            model,
            bulan
        );

        fastIteratif = ProyeksiFastIteratif(
            p,
            model,
            bulan
        );

        fastRekursif = ProyeksiFastRekursif(
            p,
            model,
            bulan
        );

        dataBulanan.push_back({

            {"month", bulan},

            {"naiveIterative", naiveIteratif},

            {"naiveRecursive", naiveRekursif},

            {"fastIterative", fastIteratif},

            {"fastRecursive", fastRekursif}

        });
    }

    // Hasil akhir pada periode yang dipilih
    json hasilAkhir = {

        {"naiveIterative", naiveIteratif},

        {"naiveRecursive", naiveRekursif},

        {"fastIterative", fastIteratif},

        {"fastRecursive", fastRekursif}

    };

    hasil["baseSales"] = GetPembelianBulanan(p);

    hasil["periodMonths"] = periode;

    hasil["popularityScore"] = popularitas;

    hasil["growthRate"] = growthRate;

    hasil["selectedAlgorithm"] = algoritma;

    hasil["finalResults"] = hasilAkhir;

    hasil["monthlySeries"] = dataBulanan;

    // Menentukan hasil algoritma pilihan
    if (algoritma == "naive_iteratif") {

        hasil["selectedProjection"] =
            naiveIteratif;

    }
    else if (algoritma == "naive_rekursif") {

        hasil["selectedProjection"] =
            naiveRekursif;

    }
    else if (algoritma == "fast_iteratif") {

        hasil["selectedProjection"] =
            fastIteratif;

    }
    else if (algoritma == "fast_rekursif") {

        hasil["selectedProjection"] =
            fastRekursif;

    }
    else {

        hasil["selectedProjection"] = nullptr;

    }

    return hasil;
}


// =========================================
// 8. MEMBACA DATA BENCHMARK CSV
// =========================================

json MuatDataBenchmark() {

    json hasil;

    hasil["success"] = false;

    hasil["unit"] = "nanoseconds";

    hasil["measurement"] = "median";

    hasil["data"] = json::array();

    // File berada di folder utama proyek
    ifstream file("hasil_benchmark_median.csv");

    if (!file.is_open()) {

        hasil["error"] =
            "File hasil_benchmark_median.csv tidak ditemukan.";

        return hasil;
    }

    // Membaca header CSV
    string header;

    if (!getline(file, header)) {

        hasil["error"] = "File benchmark kosong.";

        file.close();

        return hasil;
    }

    if (
        HurufKecil(header).find("eksponen") ==
        string::npos
    ) {

        hasil["error"] =
            "Format header CSV tidak sesuai.";

        file.close();

        return hasil;
    }

    string baris;

    int nomorBaris = 1;

    // Membaca seluruh baris data
    while (getline(file, baris)) {

        nomorBaris++;

        baris = TrimTeks(baris);

        if (baris.empty()) {
            continue;
        }

        stringstream ss(baris);

        string kolom[5];

        bool valid = true;

        // Memisahkan lima kolom CSV
        for (int i = 0; i < 5; i++) {

            if (!getline(ss, kolom[i], ',')) {

                valid = false;

                break;
            }

            kolom[i] = TrimTeks(kolom[i]);
        }

        if (!valid) {

            hasil["error"] =
                "Format data salah pada baris " +
                to_string(nomorBaris);

            file.close();

            return hasil;
        }

        try {

            int eksponen = stoi(kolom[0]);

            double naiveIteratif = stod(kolom[1]);

            double naiveRekursif = stod(kolom[2]);

            double fastIteratif = stod(kolom[3]);

            double fastRekursif = stod(kolom[4]);

            // Memeriksa validitas angka
            if (
                eksponen < 1 ||

                !isfinite(naiveIteratif) ||

                !isfinite(naiveRekursif) ||

                !isfinite(fastIteratif) ||

                !isfinite(fastRekursif) ||

                naiveIteratif < 0 ||

                naiveRekursif < 0 ||

                fastIteratif < 0 ||

                fastRekursif < 0
            ) {

                hasil["error"] =
                    "Nilai benchmark tidak valid pada baris " +
                    to_string(nomorBaris);

                file.close();

                return hasil;
            }

            // Membentuk JSON setiap baris
            json dataBaris = {

                {"exponent", eksponen},

                {"naiveIterative", naiveIteratif},

                {"naiveRecursive", naiveRekursif},

                {"fastIterative", fastIteratif},

                {"fastRecursive", fastRekursif}

            };

            hasil["data"].push_back(dataBaris);

        }
        catch (...) {

            hasil["error"] =
                "Gagal membaca angka pada baris " +
                to_string(nomorBaris);

            file.close();

            return hasil;
        }
    }

    file.close();

    hasil["count"] = hasil["data"].size();

    hasil["success"] = !hasil["data"].empty();

    if (!hasil["success"]) {

        hasil["error"] =
            "Tidak ada data benchmark yang dapat dibaca.";
    }

    return hasil;
}


// =========================================
// 9. PROGRAM UTAMA
// =========================================

int main() {

    auto app = make_shared<ExpressCpp>();

    // Memeriksa folder frontend
    string webRoot =
        filesystem::absolute("web").string();

    if (!filesystem::exists(webRoot + "/index.html")) {

        cerr << "Folder frontend tidak ditemukan!"
             << endl;

        return 1;
    }


    // =====================================
    // MEMUAT DATASET DAN MODEL
    // =====================================

    cout << "====================================" << endl;

    cout << "       AMAZON GROWTH ANALYZER" << endl;

    cout << "====================================" << endl;

    cout << "Memuat dataset Amazon..." << endl;

    StatistikDashboard statistik =
        MakeStatistikDashboard();

    if (!HitungStatistikDashboard(statistik)) {

        cerr << "Gagal menghitung statistik dataset!"
             << endl;

        return 1;
    }

    Kategori daftarKategori[MAX_KATEGORI];

    int jumlahKategori = 0;

    if (!MuatKategori(daftarKategori, jumlahKategori)) {

        cerr << "Gagal memuat kategori!"
             << endl;

        return 1;
    }

    ModelPertumbuhan model = MakeModel(
        statistik.q99Ulasan,
        statistik.ambangViral
    );


    // =====================================
    // MENYIAPKAN DATA DASHBOARD
    // =====================================

    json dashboardData = {

        {"totalProducts", statistik.totalProduk},

        {"eligibleProducts", statistik.produkLayak},

        {"viralProducts", statistik.produkViral},

        {"categoriesCount", jumlahKategori},

        {"q99Reviews", statistik.q99Ulasan},

        {"viralThreshold", statistik.ambangViral},

        {"ratingWeight", 0.4},

        {"reviewWeight", 0.6},

        {"minGrowth", 0.01},

        {"maxGrowth", 0.10}

    };

    string dashboardResponse =
        dashboardData.dump();


    // =====================================
    // API 1: HEALTH
    // =====================================

    app->Get(
        "/api/health",
        [](auto /*req*/, auto res) {

            res->Send(
                "Amazon Growth Analyzer API is running!"
            );

        }
    );


    // =====================================
    // API 2: DASHBOARD
    // =====================================

    app->Get(
        "/api/dashboard",
        [dashboardResponse](auto /*req*/, auto res) {

            res->Json(dashboardResponse);

        }
    );


    // =====================================
    // API 3: PRODUCTS
    // =====================================

    app->Get(
        "/api/products",
        [&model, &daftarKategori, &jumlahKategori]
        (auto req, auto res) {

            const auto &parameter =
                req->GetQueryParams();

            auto pencarian = parameter.find("q");

            if (pencarian == parameter.end()) {

                json error;

                error["error"] =
                    "Parameter pencarian q wajib diisi.";

                res->SetStatus(400);

                res->Json(error.dump());

                return;
            }

            string kataKunci = pencarian->second;

            if (
                kataKunci.empty() ||
                kataKunci.length() > 100
            ) {

                json error;

                error["error"] =
                    "Kata kunci harus berisi 1-100 karakter.";

                res->SetStatus(400);

                res->Json(error.dump());

                return;
            }

            json hasil = CariProdukDataset(
                kataKunci,
                model,
                daftarKategori,
                jumlahKategori
            );

            if (hasil.contains("error")) {

                res->SetStatus(500);

                res->Json(hasil.dump());

                return;
            }

            res->Json(hasil.dump());

        }
    );


    // =====================================
    // API 4: SALES PROJECTION
    // =====================================

    app->Get(
        "/api/projection",
        [&model](auto req, auto res) {

            const auto &parameter =
                req->GetQueryParams();

            auto asinParameter =
                parameter.find("asin");

            auto periodeParameter =
                parameter.find("months");

            auto algoritmaParameter =
                parameter.find("algorithm");

            // Memeriksa kelengkapan parameter
            if (
                asinParameter == parameter.end() ||
                periodeParameter == parameter.end() ||
                algoritmaParameter == parameter.end()
            ) {

                json error;

                error["error"] =
                    "Parameter asin, months, dan algorithm wajib diisi.";

                res->SetStatus(400);

                res->Json(error.dump());

                return;
            }

            string asin = asinParameter->second;

            string periodeTeks =
                periodeParameter->second;

            string algoritma =
                algoritmaParameter->second;

            // Memeriksa ASIN
            if (
                asin.empty() ||
                asin.length() > 32
            ) {

                json error;

                error["error"] = "ASIN tidak valid.";

                res->SetStatus(400);

                res->Json(error.dump());

                return;
            }

            // Memeriksa format periode
            int periode;

            try {

                size_t posisi;

                periode = stoi(
                    periodeTeks,
                    &posisi
                );

                if (posisi != periodeTeks.length()) {

                    throw invalid_argument(
                        "Format periode tidak valid."
                    );
                }

            }
            catch (...) {

                json error;

                error["error"] =
                    "Periode harus berupa angka bulat.";

                res->SetStatus(400);

                res->Json(error.dump());

                return;
            }

            if (
                periode < 0 ||
                periode > MAKS_PERIODE_PROYEKSI
            ) {

                json error;

                error["error"] =
                    "Periode harus antara 0 sampai 120 bulan.";

                res->SetStatus(400);

                res->Json(error.dump());

                return;
            }

            // Memeriksa pilihan algoritma
            bool algoritmaValid =
                algoritma == "all" ||
                algoritma == "naive_iteratif" ||
                algoritma == "naive_rekursif" ||
                algoritma == "fast_iteratif" ||
                algoritma == "fast_rekursif";

            if (!algoritmaValid) {

                json error;

                error["error"] =
                    "Pilihan algoritma tidak valid.";

                res->SetStatus(400);

                res->Json(error.dump());

                return;
            }

            // Mencari produk
            Produk p;

            if (!CariProdukBerdasarkanASIN(asin, p)) {

                json error;

                error["error"] =
                    "Produk dengan ASIN tersebut tidak ditemukan.";

                res->SetStatus(404);

                res->Json(error.dump());

                return;
            }

            // Memeriksa kelayakan produk
            if (!LayakAnalisis(p)) {

                json error;

                error["error"] =
                    "Produk tidak memenuhi kriteria analisis.";

                res->SetStatus(422);

                res->Json(error.dump());

                return;
            }

            // Memeriksa status viral
            if (!IsProdukViral(p, model)) {

                json error;

                error["error"] =
                    "Produk bukan termasuk kategori viral.";

                res->SetStatus(422);

                res->Json(error.dump());

                return;
            }

            // Menghitung proyeksi
            json hasil = HitungProyeksiEmpatAlgoritma(
                p,
                model,
                periode,
                algoritma
            );

            hasil["success"] = true;

            hasil["product"] = {

                {"asin", GetASIN(p)},

                {"title", GetNamaProduk(p)},

                {"rating", GetRating(p)},

                {"reviews", GetJumlahUlasan(p)},

                {"boughtInLastMonth",
                    GetPembelianBulanan(p)}

            };

            res->Json(hasil.dump());

        }
    );


    // =====================================
    // API 5: BENCHMARK
    // =====================================

    app->Get(
        "/api/benchmark",
        [](auto /*req*/, auto res) {

            json hasil = MuatDataBenchmark();

            if (!hasil["success"].get<bool>()) {

                res->SetStatus(500);

                res->Json(hasil.dump());

                return;
            }

            res->Json(hasil.dump());

        }
    );


    // =====================================
    // STATIC FILE WEBSITE
    // =====================================

    StaticFileProvider staticFiles(webRoot);

    app->Use(staticFiles);


    // =====================================
    // MENJALANKAN SERVER
    // =====================================

    const char* portEnvironment = std::getenv("PORT");

    const uint16_t port = (portEnvironment != nullptr)
        ? static_cast<uint16_t>(std::stoi(portEnvironment))
        : 3000;

    cout << endl;

    cout << "Dataset berhasil diproses!" << endl;

    cout << "Total Produk : "
         << statistik.totalProduk << endl;

    cout << "Produk Layak : "
         << statistik.produkLayak << endl;

    cout << "Produk Viral : "
         << statistik.produkViral << endl;

    cout << "Kategori     : "
         << jumlahKategori << endl;

    cout << endl;

    cout << "Server berhasil dijalankan!" << endl;

    cout << "Website: http://localhost:"
         << port << endl;

    cout << "Dashboard API: http://localhost:"
         << port << "/api/dashboard" << endl;

    cout << "Products API: http://localhost:"
         << port << "/api/products?q=Bissell" << endl;

    cout << "Projection API: /api/projection" << endl;

    cout << "Benchmark API: http://localhost:"
         << port << "/api/benchmark" << endl;

    app->Listen(
        port,
        [](auto ec) {

            if (ec) {

                cerr << "Server gagal dijalankan: "
                     << ec.message() << endl;

            }

        }
    ).Run();

    return 0;
}
