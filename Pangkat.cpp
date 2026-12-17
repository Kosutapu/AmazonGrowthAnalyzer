#include "Pangkat.h"

// Konstruktor
Pangkat MakePangkat(double basis, int eksponen) {
    Pangkat p;

    p.basis = basis;
    p.eksponen = eksponen;

    return p;
}

// Selector
double GetBasis(Pangkat p) {
    return p.basis;
}

int GetEksponen(Pangkat p) {
    return p.eksponen;
}

// Validator
bool IsValidPangkat(Pangkat p) {
    return GetEksponen(p) >= 0;
}

// Naive Iteratif
double NaiveIteratif(Pangkat p) {
    double hasil;
    double basis;
    int eksponen;
    int i;

    hasil = 1;
    basis = GetBasis(p);
    eksponen = GetEksponen(p);

    for (i = 0; i < eksponen; i++) {
        hasil = hasil * basis;
    }

    return hasil;
}

// Fungsi bantu Naive Rekursif
double NaiveRekursifBantu(double basis, int eksponen) {
    if (eksponen == 0) {
        return 1;
    }

    return basis * NaiveRekursifBantu(basis, eksponen - 1);
}

// Naive Rekursif
double NaiveRekursif(Pangkat p) {
    return NaiveRekursifBantu(
        GetBasis(p),
        GetEksponen(p)
    );
}

// Fast Iteratif
double FastIteratif(Pangkat p) {
    double hasil;
    double basisKerja;
    int eksponenKerja;

    hasil = 1;
    basisKerja = GetBasis(p);
    eksponenKerja = GetEksponen(p);

    while (eksponenKerja > 0) {

        if (eksponenKerja % 2 == 1) {
            hasil = hasil * basisKerja;
        }

        basisKerja = basisKerja * basisKerja;
        eksponenKerja = eksponenKerja / 2;
    }

    return hasil;
}

// Fungsi bantu Fast Rekursif
double FastRekursifBantu(double basis, int eksponen) {
    double setengah;

    if (eksponen == 0) {
        return 1;
    }

    setengah = FastRekursifBantu(basis, eksponen / 2);

    if (eksponen % 2 == 0) {
        return setengah * setengah;
    }

    return basis * setengah * setengah;
}

// Fast Rekursif
double FastRekursif(Pangkat p) {
    return FastRekursifBantu(
        GetBasis(p),
        GetEksponen(p)
    );
}