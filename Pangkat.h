#ifndef PANGKAT_H_INCLUDED
#define PANGKAT_H_INCLUDED

struct Pangkat {
    double basis;
    int eksponen;
};

// Konstruktor
Pangkat MakePangkat(double basis, int eksponen);

// Selector
double GetBasis(Pangkat p);
int GetEksponen(Pangkat p);

// Validator
bool IsValidPangkat(Pangkat p);

// Deklarasi empat algoritma
double NaiveIteratif(Pangkat p);
double NaiveRekursif(Pangkat p);

double FastIteratif(Pangkat p);
double FastRekursif(Pangkat p);

#endif