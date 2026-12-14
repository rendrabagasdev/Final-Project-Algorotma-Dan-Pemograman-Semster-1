#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <limits>
#include "../data/data_transaksi.cpp"
#include "../data/data_pesanan.cpp"

using namespace std;

// Pengganti to_string() agar kompatibel dengan semua versi C++
string intKeStringAdmin(long long angka)
{
    ostringstream oss;
    oss << angka;
    return oss.str();
}

void clearScreenAdmin()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void jedaMenuAdmin(const string &pesan = "Tekan Enter untuk kembali...")
{
    cout << "\n"
         << pesan;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string formatRupiahAdmin(long long angka)
{
    string s = intKeStringAdmin(angka);
    int pos = static_cast<int>(s.length()) - 3;
    while (pos > 0)
    {
        s.insert(pos, ".");
        pos -= 3;
    }
    return s;
}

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
        clearScreenAdmin();
        tampilkanMenuAdmin();

        if (!pesanError.empty())
        {
            cout << "[!] " << pesanError << "\n";
            cout << "--------------------------------------------------------------\n";
            pesanError = "";
        }

        // 2. Input Pilihan
        cout << "Masukkan pilihan (1-3): ";
        if (!(cin >> pilihan))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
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
    clearScreenAdmin();
    cout << "==============================================================\n";
    cout << "                          MENU UTAMA                          \n";
    cout << "==============================================================\n";
    cout << "[i] Berpindah ke halaman Menu Utama...\n";
    // TODO: Panggil fungsi menu utama project di sini
}

void prosesRekapPenjualan()
{
    clearScreenAdmin();
    cout << "==============================================================\n";
    cout << "                  REKAP PENJUALAN TRANSAKSI                   \n";
    cout << "==============================================================\n";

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
         << setw(11) << "Kursi" << "| "
         << setw(5) << "Tiket" << "| "
         << setw(5) << "F&B" << "| Jml\n";
    cout << "--------------------------------------------------------------\n";

    // Isi Tabel dari vector riwayatTransaksi
    for (const auto &trx : riwayatTransaksi)
    {
        string daftarKursi = "";
        for (size_t i = 0; i < trx.tempatDuduk.size(); i++)
        {
            daftarKursi += trx.tempatDuduk[i];
            if (i < trx.tempatDuduk.size() - 1)
            {
                daftarKursi += ",";
            }
        }
        if (daftarKursi.empty())
        {
            daftarKursi = "-";
        }

        cout << left << setw(5) << trx.idTransaksi << "| "
             << setw(11) << trx.tanggal << "| "
             << setw(6) << trx.jam << "| "
             << setw(5) << trx.idFilm << "| "
             << setw(11) << daftarKursi << "| "
             << setw(5) << trx.jumlahTiket << "| "
             << setw(5) << (trx.idMakanan.empty() ? "-" : trx.idMakanan) << "| "
             << trx.jumlahMakanan << "\n";

        totalTiketTerjual += trx.jumlahTiket;
        totalFnBTerjual += trx.jumlahMakanan;
    }

    cout << "--------------------------------------------------------------\n";
    cout << left << setw(21) << "Total Transaksi" << ": " << riwayatTransaksi.size() << " transaksi\n";
    cout << left << setw(21) << "Total Tiket Terjual" << ": " << totalTiketTerjual << " tiket\n";
    cout << left << setw(21) << "Total Item F&B" << ": " << totalFnBTerjual << " item\n";
}

void prosesTotalPendapatan()
{
    clearScreenAdmin();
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
        pendapatanTiket += trx.totalHargaTiket;
        pendapatanMakanan += trx.totalHargaMakanan;
    }

    long long grandTotal = pendapatanTiket + pendapatanMakanan;

    cout << left << setw(32) << "Kategori Pendapatan" << "| Nominal\n";
    cout << "--------------------------------------------------------------\n";

    cout << left << setw(32) << "Pendapatan Tiket Bioskop"
         << "| Rp " << right << setw(15) << formatRupiahAdmin(pendapatanTiket) << "\n";

    cout << left << setw(32) << "Pendapatan Makanan & Minuman"
         << "| Rp " << right << setw(15) << formatRupiahAdmin(pendapatanMakanan) << "\n";

    cout << "--------------------------------------------------------------\n";
    cout << left << setw(32) << "TOTAL KESELURUHAN"
         << "| Rp " << right << setw(15) << formatRupiahAdmin(grandTotal) << "\n";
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
