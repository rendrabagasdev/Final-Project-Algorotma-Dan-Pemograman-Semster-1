#pragma once
#include <string>
#include <vector>
#include "data_film.cpp"
#include "data_makanan.cpp"

using namespace std;

// ==========================================================
// MODEL PESANAN (Draft / Keranjang Sementara Sebelum Bayar)
// ==========================================================
struct PesananFnB
{
    string idMakanan; // Foreign key ke daftarMakanan
    int jumlah;
};

struct Pesanan
{
    string idFilm;                // Kosong jika hanya pesan F&B
    vector<string> tempatDuduk;   // Kursi sementara (belum terkunci permanen)
    vector<PesananFnB> daftarFnB; // Item F&B sementara
};

// Keranjang pesanan aktif lintas file (selalu di-reset setelah checkout atau batal)
Pesanan pesananAktif;

// ==========================================================
// KALKULASI PESANAN (Dihitung dari master harga)
// ==========================================================
inline int hitungSubtotalFnB(const PesananFnB &item)
{
    return getHargaMakanan(item.idMakanan) * item.jumlah;
}

inline int hitungTotalFnB(const vector<PesananFnB> &daftarPesanan)
{
    int total = 0;
    for (const auto &item : daftarPesanan)
    {
        total += hitungSubtotalFnB(item);
    }
    return total;
}

inline int hitungJumlahTiket(const Pesanan &p)
{
    return static_cast<int>(p.tempatDuduk.size());
}

inline int hitungTotalHargaTiket(const Pesanan &p)
{
    if (p.idFilm.empty())
    {
        return 0;
    }
    return getHargaFilm(p.idFilm) * hitungJumlahTiket(p);
}

inline int hitungTotalJumlahFnB(const Pesanan &p)
{
    int total = 0;
    for (const auto &item : p.daftarFnB)
    {
        total += item.jumlah;
    }
    return total;
}

inline int hitungTotalHargaFnB(const Pesanan &p)
{
    return hitungTotalFnB(p.daftarFnB);
}

inline int hitungTotalPesanan(const Pesanan &p)
{
    return hitungTotalHargaTiket(p) + hitungTotalHargaFnB(p);
}

// ==========================================================
// ALGORITMA MANAJEMEN PESANAN
// ==========================================================
inline bool pesananKosong(const Pesanan &p)
{
    return p.tempatDuduk.empty() && p.daftarFnB.empty();
}

inline void resetPesanan(Pesanan &p)
{
    p.idFilm.clear();
    p.tempatDuduk.clear();
    p.daftarFnB.clear();
}

inline bool tambahItemFnB(Pesanan &p, const string &idMakanan, int qty)
{
    if (qty <= 0 || daftarMakanan.find(idMakanan) == daftarMakanan.end())
    {
        return false;
    }

    for (size_t i = 0; i < p.daftarFnB.size(); i++)
    {
        if (p.daftarFnB[i].idMakanan == idMakanan)
        {
            p.daftarFnB[i].jumlah += qty;
            return true;
        }
    }

    p.daftarFnB.push_back({idMakanan, qty});
    return true;
}

inline bool hapusItemFnB(Pesanan &p, const string &idMakanan)
{
    for (size_t i = 0; i < p.daftarFnB.size(); i++)
    {
        if (p.daftarFnB[i].idMakanan == idMakanan)
        {
            p.daftarFnB.erase(p.daftarFnB.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

inline bool pilihTiketPesanan(Pesanan &p, const string &idFilm, const vector<string> &kursi)
{
    if (daftarFilm.find(idFilm) == daftarFilm.end() || kursi.empty())
    {
        return false;
    }

    for (size_t i = 0; i < kursi.size(); i++)
    {
        if (kursi[i].empty())
        {
            return false;
        }
        for (size_t j = i + 1; j < kursi.size(); j++)
        {
            if (kursi[i] == kursi[j])
            {
                return false;
            }
        }
    }

    p.idFilm = idFilm;
    p.tempatDuduk = kursi;
    return true;
}
