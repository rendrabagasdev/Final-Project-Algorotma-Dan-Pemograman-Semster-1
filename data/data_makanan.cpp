#pragma once
#include <string>

using namespace std;

const int JUMLAH_MAKANAN = 5;

struct DetailMakanan {
    string idMakanan;
    string namaMakanan;
    int harga; // Wajib ada
};

const DetailMakanan Makanan[JUMLAH_MAKANAN] = {
    {"M01", "Popcorn (Small)",     25000},
    {"M02", "Popcorn (Medium)",    35000},
    {"M03", "Popcorn (Large)",     45000},
    {"M04", "Soft Drink (Small)",  15000},
    {"M05", "Soft Drink (Medium)", 20000}
};