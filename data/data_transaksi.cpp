#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include "data_pesanan.cpp"

using namespace std;

// ==========================================================
// MODEL TRANSAKSI (Bukti Sah yang Sudah Dibayar & Final)
// ==========================================================
struct Transaksi
{
    string idTransaksi;    // ID bukti transaksi sah (T001, T002, ...)
    Pesanan detailPesanan; // Data pesanan yang sudah dibayar
    string tanggal;        // Format YYYY-MM-DD
    string jam;            // Format HH:MM
    int uangTunai;         // Nominal dibayar pembeli
    int kembalian;         // uangTunai - totalBayar
};

vector<Transaksi> riwayatTransaksi = {
    {"T001", {"F01", {"A1", "A2"}, {{"M01", 1}}}, "2023-10-01", "19:00", 200000, 45000},
    {"T002", {"F02", {"A3"}, {{"M02", 2}}}, "2023-10-02", "20:30", 150000, 40000}};

// ==========================================================
// KALKULASI TRANSAKSI
// ==========================================================
inline int hitungJumlahTiket(const Transaksi &trx)
{
    return hitungJumlahTiket(trx.detailPesanan);
}

inline int hitungTotalHargaTiket(const Transaksi &trx)
{
    return hitungTotalHargaTiket(trx.detailPesanan);
}

inline int hitungTotalJumlahMakanan(const Transaksi &trx)
{
    return hitungTotalJumlahFnB(trx.detailPesanan);
}

inline int hitungTotalHargaMakanan(const Transaksi &trx)
{
    return hitungTotalHargaFnB(trx.detailPesanan);
}

inline int hitungGrandTotalTransaksi(const Transaksi &trx)
{
    return hitungTotalPesanan(trx.detailPesanan);
}

// ==========================================================
// ALGORITMA VALIDASI & CHECKOUT (PESANAN -> TRANSAKSI)
// ==========================================================
inline bool isKursiTerisi(const string &idFilm, const string &kodeKursi)
{
    if (idFilm.empty() || kodeKursi.empty())
    {
        return false;
    }

    for (const auto &trx : riwayatTransaksi)
    {
        if (trx.detailPesanan.idFilm == idFilm)
        {
            for (const auto &kursi : trx.detailPesanan.tempatDuduk)
            {
                if (kursi == kodeKursi)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

inline bool validasiPesananUntukCheckout(const Pesanan &p, string &pesanError)
{
    if (pesananKosong(p))
    {
        pesanError = "Pesanan masih kosong.";
        return false;
    }

    if (!p.idFilm.empty() || !p.tempatDuduk.empty())
    {
        if (daftarFilm.find(p.idFilm) == daftarFilm.end())
        {
            pesanError = "ID film tidak valid.";
            return false;
        }
        if (p.tempatDuduk.empty())
        {
            pesanError = "Kursi belum dipilih.";
            return false;
        }

        for (size_t i = 0; i < p.tempatDuduk.size(); i++)
        {
            const string &kursi = p.tempatDuduk[i];
            if (kursi.empty())
            {
                pesanError = "Kode kursi tidak boleh kosong.";
                return false;
            }
            for (size_t j = i + 1; j < p.tempatDuduk.size(); j++)
            {
                if (kursi == p.tempatDuduk[j])
                {
                    pesanError = "Terdapat kursi duplikat (" + kursi + ") dalam pesanan.";
                    return false;
                }
            }
            if (isKursiTerisi(p.idFilm, kursi))
            {
                pesanError = "Kursi " + kursi + " sudah terisi pada transaksi sebelumnya.";
                return false;
            }
        }
    }

    for (const auto &item : p.daftarFnB)
    {
        if (daftarMakanan.find(item.idMakanan) == daftarMakanan.end())
        {
            pesanError = "Menu F&B tidak ditemukan (" + item.idMakanan + ").";
            return false;
        }
        if (item.jumlah <= 0)
        {
            pesanError = "Jumlah item F&B harus lebih dari 0.";
            return false;
        }
    }

    pesanError.clear();
    return true;
}

inline string generateIdTransaksi()
{
    ostringstream oss;
    oss << "T" << setw(3) << setfill('0') << (riwayatTransaksi.size() + 1);
    return oss.str();
}

inline bool prosesCheckoutPesanan(Pesanan &pesanan, int uangTunai, const string &tanggal, const string &jam, Transaksi &hasilTransaksi, string &pesanError)
{
    if (!validasiPesananUntukCheckout(pesanan, pesanError))
    {
        return false;
    }

    int totalBayar = hitungTotalPesanan(pesanan);
    if (uangTunai < totalBayar)
    {
        pesanError = "Uang tunai kurang dari total pembayaran.";
        return false;
    }

    Transaksi baru;
    baru.idTransaksi = generateIdTransaksi();
    baru.detailPesanan = pesanan;
    baru.tanggal = tanggal;
    baru.jam = jam;
    baru.uangTunai = uangTunai;
    baru.kembalian = uangTunai - totalBayar;

    riwayatTransaksi.push_back(baru);
    hasilTransaksi = baru;
    resetPesanan(pesanan);
    pesanError.clear();
    return true;
}
