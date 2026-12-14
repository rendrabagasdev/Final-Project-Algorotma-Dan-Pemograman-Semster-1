#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include "../data/universal.cpp"
#include "../data/data_transaksi.cpp"

using namespace std;

void tampilkanMenuAdmin()
{
    cout << "==============================================================\n";
    cout << "                       PANEL MENU ADMIN                       \n";
    cout << "==============================================================\n";
    cout << "1. Rekap Penjualan\n";
    cout << "2. Total Pendapatan\n";
    cout << "3. Kembali Ke Menu Utama\n";
    cout << "--------------------------------------------------------------\n";
}

// ==========================================
// DEKLARASI FUNGSI FITUR
// ==========================================
void menuUtama();
void prosesRekapPenjualan();
void prosesTotalPendapatan();

// ==========================================
// ALUR UTAMA MENU ADMIN (SESUAI FLOWCHART)
// ==========================================
void menuAdmin()
{
    int pilihan;
    string kembali;
    string pesanError = "";

    while (true)
    {
        // 1. Bersihkan layar & Cetak Menu Admin
        clearScreen();
        tampilkanMenuAdmin();

        if (!pesanError.empty())
        {
            cout << "[!] " << pesanError << "\n";
            cout << "--------------------------------------------------------------\n";
            pesanError = "";
        }

        // 2. Input Pilihan
        cout << "Masukkan pilihan (1-3): ";
        if (!bacaAngka(pilihan))
        {
            pesanError = "Input Tidak Valid! Harap masukkan angka.";
            continue;
        }

        // 3. Percabangan Pilihan
        if (pilihan == 1)
        {
            prosesRekapPenjualan();
        }
        else if (pilihan == 2)
        {
            prosesTotalPendapatan();
        }
        else if (pilihan == 3)
        {
            menuUtama();
            break;
        }
        else
        {
            pesanError = "Input Tidak Valid! Pilih angka 1 - 3.";
            continue;
        }

        // 4. Konfirmasi Kembali Ke Menu Admin (Hanya untuk pilihan 1 & 2)
        cout << "\n--------------------------------------------------------------\n";
        while (true)
        {
            cout << "Kembali Ke Menu Admin? (Ya/Tidak): ";
            cin >> kembali;

            if (kembali == "Ya" || kembali == "ya" || kembali == "YA")
            {
                break;
            }
            else if (kembali == "Tidak" || kembali == "tidak" || kembali == "TIDAK")
            {
                menuUtama();
                return;
            }
            else
            {
                cout << "[!] Ketik 'Ya' atau 'Tidak'.\n";
            }
        }
    }
}

// ==========================================
// DEFINISI FUNGSI FITUR
// ==========================================
void menuUtama()
{
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          MENU UTAMA                          \n";
    cout << "==============================================================\n";
    cout << "[i] Berpindah ke halaman Menu Utama...\n";
    // TODO: Panggil fungsi menu utama project di sini
}

void prosesRekapPenjualan()
{
    clearScreen();
    cout << "=============================================================================\n";
    cout << "                     REKAP PENJUALAN TRANSAKSI (LUNAS)                       \n";
    cout << "=============================================================================\n";

    if (riwayatTransaksi.empty())
    {
        cout << "[i] Belum ada data transaksi yang tercatat.\n";
        return;
    }

    int totalTiketTerjual = 0;
    int totalFnBTerjual = 0;

    // Header Tabel
    cout << left << setw(5) << "ID" << "| "
         << setw(11) << "Tanggal" << "| "
         << setw(6) << "Jam" << "| "
         << setw(5) << "Film" << "| "
         << setw(10) << "Kursi" << "| "
         << setw(5) << "Tiket" << "| "
         << setw(8) << "F&B" << "| "
         << setw(4) << "Jml" << "| Total\n";
    cout << "-----------------------------------------------------------------------------\n";

    // Isi Tabel dari vector riwayatTransaksi
    for (const auto &trx : riwayatTransaksi)
    {
        const Pesanan &p = trx.detailPesanan;

        string daftarKursi = "";
        for (size_t i = 0; i < p.tempatDuduk.size(); i++)
        {
            daftarKursi += p.tempatDuduk[i];
            if (i < p.tempatDuduk.size() - 1)
            {
                daftarKursi += ",";
            }
        }
        if (daftarKursi.empty())
        {
            daftarKursi = "-";
        }

        string daftarFnBStr = "";
        for (size_t i = 0; i < p.daftarFnB.size(); i++)
        {
            daftarFnBStr += p.daftarFnB[i].idMakanan;
            if (i < p.daftarFnB.size() - 1)
            {
                daftarFnBStr += ",";
            }
        }
        if (daftarFnBStr.empty())
        {
            daftarFnBStr = "-";
        }

        int jmlTiket = hitungJumlahTiket(trx);
        int jmlMakanan = hitungTotalJumlahMakanan(trx);
        int grandTotal = hitungGrandTotalTransaksi(trx);

        cout << left << setw(5) << trx.idTransaksi << "| "
             << setw(11) << trx.tanggal << "| "
             << setw(6) << trx.jam << "| "
             << setw(5) << (p.idFilm.empty() ? "-" : p.idFilm) << "| "
             << setw(10) << daftarKursi << "| "
             << setw(5) << jmlTiket << "| "
             << setw(8) << daftarFnBStr << "| "
             << setw(4) << jmlMakanan << "| Rp "
             << formatRupiah(grandTotal) << "\n";

        totalTiketTerjual += jmlTiket;
        totalFnBTerjual += jmlMakanan;
    }

    cout << "-----------------------------------------------------------------------------\n";
    cout << left << setw(21) << "Total Transaksi" << ": " << riwayatTransaksi.size() << " transaksi\n";
    cout << left << setw(21) << "Total Tiket Terjual" << ": " << totalTiketTerjual << " tiket\n";
    cout << left << setw(21) << "Total Item F&B" << ": " << totalFnBTerjual << " item\n";
}

void prosesTotalPendapatan()
{
    clearScreen();
    cout << "==============================================================\n";
    cout << "                   LAPORAN TOTAL PENDAPATAN                   \n";
    cout << "==============================================================\n";

    if (riwayatTransaksi.empty())
    {
        cout << "[i] Belum ada data transaksi yang tercatat.\n";
        return;
    }

    long long pendapatanTiket = 0;
    long long pendapatanMakanan = 0;

    for (const auto &trx : riwayatTransaksi)
    {
        pendapatanTiket += hitungTotalHargaTiket(trx);
        pendapatanMakanan += hitungTotalHargaMakanan(trx);
    }

    long long grandTotal = pendapatanTiket + pendapatanMakanan;

    cout << left << setw(32) << "Kategori Pendapatan" << "| Nominal\n";
    cout << "--------------------------------------------------------------\n";

    cout << left << setw(32) << "Pendapatan Tiket Bioskop"
         << "| Rp " << right << setw(15) << formatRupiah(pendapatanTiket) << "\n";

    cout << left << setw(32) << "Pendapatan Makanan & Minuman"
         << "| Rp " << right << setw(15) << formatRupiah(pendapatanMakanan) << "\n";

    cout << "--------------------------------------------------------------\n";
    cout << left << setw(32) << "TOTAL KESELURUHAN"
         << "| Rp " << right << setw(15) << formatRupiah(grandTotal) << "\n";
    cout << "==============================================================\n";
}

// ==========================================
// PROGRAM UTAMA (TEST MANDIRI)
// ==========================================
#ifndef MAIN_UTAMA
int main()
{
    menuAdmin();
    return 0;
}
#endif
