#pragma once
#include <string>
#include <vector>
#include "data_pesanan.cpp"

using namespace std;

// ==========================================================
// MODEL TRANSAKSI (Bukti Sah yang Sudah Dibayar & Final)
// ==========================================================
struct Transaksi
{
    string idTransaksi;
    Pesanan detailPesanan;
    string judulFilm;  // Snapshot judul film (kosong jika F&B saja)
    string studioFilm; // Snapshot nama & tipe studio (kosong jika F&B saja)
    long long totalTiket;    // Snapshot total tiket saat transaksi
    long long totalFnB;      // Snapshot total F&B saat transaksi
    long long totalBayar;    // Snapshot total keseluruhan (totalTiket + totalFnB)
    string tanggal;
    string jam;
    long long uangTunai;
    long long kembalian;
};

vector<Transaksi> riwayatTransaksi = {
    {"T001", {"F01", {"A1", "A2"}, {{"M01", 1}}}, "Dune: Part Two", "Studio 1 (IMAX)", 130000, 25000, 155000, "2026-01-10", "12:30", 200000, 45000},
    {"T002", {"F02", {"A3"}, {{"M02", 2}}}, "Agak Laen", "Studio 2 (Reguler)", 40000, 70000, 110000, "2026-01-10", "14:45", 150000, 40000}};

// ==========================================================
// FUNGSI TRANSAKSI
// ==========================================================
bool isKursiTerisi(string idFilm, string kodeKursi)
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

string buatIdTransaksi()
{
    int nomor = (int)riwayatTransaksi.size() + 1;
    if (nomor < 10)
    {
        return "T00" + to_string(nomor);
    }
    if (nomor < 100)
    {
        return "T0" + to_string(nomor);
    }
    return "T" + to_string(nomor);
}

Transaksi simpanTransaksi(Pesanan &pesanan, long long uangTunai, string tanggal, string jam)
{
    long long totalTiket = hitungTotalTiket(pesanan);
    long long totalFnB = hitungTotalFnB(pesanan);
    long long totalBayar = totalTiket + totalFnB;

    Transaksi baru;
    baru.idTransaksi = buatIdTransaksi();
    baru.detailPesanan = pesanan;

    if (!pesanan.idFilm.empty() && daftarFilm.find(pesanan.idFilm) != daftarFilm.end())
    {
        baru.judulFilm = daftarFilm.at(pesanan.idFilm).judul;
        baru.studioFilm = getLabelStudioFilm(pesanan.idFilm);
    }

    baru.totalTiket = totalTiket;
    baru.totalFnB = totalFnB;
    baru.totalBayar = totalBayar;
    baru.tanggal = tanggal;
    baru.jam = jam;
    baru.uangTunai = uangTunai;
    baru.kembalian = uangTunai - totalBayar;

    riwayatTransaksi.push_back(baru);
    resetPesanan(pesanan);
    return baru;
}
