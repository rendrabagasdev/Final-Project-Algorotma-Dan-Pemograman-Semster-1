#pragma once
#include <string>
#include <vector>
#include "data_film.cpp"
#include "data_makanan.cpp"

using namespace std;

// ==========================================================
// MODEL PESANAN (Keranjang Sementara Sebelum Bayar)
// ==========================================================
struct PesananFnB
{
    string idMakanan;
    int jumlah;
};

struct Pesanan
{
    string idFilm;              // Kosong jika hanya pesan F&B
    vector<string> tempatDuduk; // Kursi sementara
    vector<PesananFnB> daftarFnB;
};

// Keranjang pesanan aktif lintas file
Pesanan pesananAktif;

// ==========================================================
// KALKULASI PESANAN
// ==========================================================
int hitungSubtotalFnB(PesananFnB item)
{
    return getHargaMakanan(item.idMakanan) * item.jumlah;
}

int hitungTotalTiket(Pesanan p)
{
    if (p.idFilm.empty())
    {
        return 0;
    }
    return getHargaFilm(p.idFilm) * (int)p.tempatDuduk.size();
}

int hitungTotalFnB(Pesanan p)
{
    int total = 0;
    for (const auto &item : p.daftarFnB)
    {
        total += hitungSubtotalFnB(item);
    }
    return total;
}

int hitungJumlahFnB(Pesanan p)
{
    int total = 0;
    for (const auto &item : p.daftarFnB)
    {
        total += item.jumlah;
    }
    return total;
}

int hitungTotalPesanan(Pesanan p)
{
    return hitungTotalTiket(p) + hitungTotalFnB(p);
}

// ==========================================================
// MANAJEMEN KERANJANG PESANAN
// ==========================================================
bool pesananKosong(Pesanan p)
{
    return p.tempatDuduk.empty() && p.daftarFnB.empty();
}

void resetPesanan(Pesanan &p)
{
    p.idFilm.clear();
    p.tempatDuduk.clear();
    p.daftarFnB.clear();
}

void tambahItemFnB(Pesanan &p, string idMakanan, int qty)
{
    if (qty <= 0)
    {
        return;
    }

    for (int i = 0; i < (int)p.daftarFnB.size(); i++)
    {
        if (p.daftarFnB[i].idMakanan == idMakanan)
        {
            p.daftarFnB[i].jumlah += qty;
            return;
        }
    }

    p.daftarFnB.push_back({idMakanan, qty});
}

bool hapusItemFnB(Pesanan &p, string idMakanan)
{
    for (int i = 0; i < (int)p.daftarFnB.size(); i++)
    {
        if (p.daftarFnB[i].idMakanan == idMakanan)
        {
            p.daftarFnB.erase(p.daftarFnB.begin() + i);
            return true;
        }
    }
    return false;
}
