#pragma once
#include <string>
#include <vector>

using namespace std;

struct PesananFnB {
    string idMakanan;
    string namaMakanan;
    int jumlah;
    int subtotal;
};

// Keranjang pesanan F&B yang dapat diakses lintas file
vector<PesananFnB> keranjangFnB;