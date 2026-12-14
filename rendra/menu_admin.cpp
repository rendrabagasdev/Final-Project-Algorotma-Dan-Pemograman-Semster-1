#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <cstdlib>

using namespace std;

#include "../data/universal.cpp"
#include "../data/data_transaksi.cpp"
#include "../data/data_pesanan.cpp"

void tampilkanHeader(string judul, int lebar = 72)
{
    clearScreen();
    cout << CYAN << BOLD;
    cout << "+" << string(lebar - 2, '=') << "+" << endl;
    cout << "| " << left << setw(lebar - 4) << judul << " |" << endl;
    cout << "+" << string(lebar - 2, '=') << "+" << RESET << endl;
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
        // 1. Bersihkan layar & Cetak Menu Admin dengan Styling
        tampilkanHeader("PANEL MENU ADMIN", 44);

        if (!pesanError.empty())
        {
            cout << RED << " [!] " << pesanError << RESET << endl;
            cout << "+" << string(42, '-') << "+" << endl;
            pesanError = "";
        }

        cout << "|  " << YELLOW << "[1]" << RESET << " Rekap Penjualan                     |" << endl;
        cout << "|  " << YELLOW << "[2]" << RESET << " Total Pendapatan                    |" << endl;
        cout << "|  " << YELLOW << "[3]" << RESET << " Kembali Ke Menu Utama               |" << endl;
        cout << "+" << string(42, '-') << "+" << endl;

        // 2. Input Pilihan
        cout << BOLD << " >> Masukkan pilihan (1-3): " << RESET;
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
        cout << "\n+" << string(42, '-') << "+" << endl;
        while (true)
        {
            cout << BOLD << " >> Kembali Ke Menu Admin? (Ya/Tidak): " << RESET;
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
                cout << RED << " [!] Ketik 'Ya' atau 'Tidak'." << RESET << endl;
            }
        }
    }
}

// ==========================================
// DEFINISI FUNGSI FITUR
// ==========================================
void menuUtama()
{
    tampilkanHeader("MENU UTAMA", 44);
    cout << GREEN << " [i] Berpindah ke halaman Menu Utama..." << RESET << endl;
    // TODO: Panggil fungsi menu utama project di sini
}

void prosesRekapPenjualan()
{
    tampilkanHeader("REKAP PENJUALAN TRANSAKSI", 86);

    if (riwayatTransaksi.empty())
    {
        cout << YELLOW << " [i] Belum ada data transaksi yang tercatat." << RESET << endl;
        return;
    }

    int totalTiketTerjual = 0;
    int totalFnBTerjual = 0;

    // Header Tabel
    cout << BOLD;
    cout << "| " << left << setw(6) << "ID"
         << "| " << left << setw(12) << "Tanggal"
         << "| " << left << setw(7) << "Jam"
         << "| " << left << setw(7) << "Film"
         << "| " << left << setw(14) << "Kursi"
         << "| " << right << setw(6) << "Tiket"
         << "| " << left << setw(7) << "F&B"
         << "| " << right << setw(6) << "Jml"
         << " |" << endl;
    cout << "+" << string(84, '-') << "+" << RESET << endl;

    // Isi Tabel dari vector riwayatTransaksi
    for (const auto &trx : riwayatTransaksi)
    {
        // Gabungkan daftar kursi (misal: "A1, A2")
        string daftarKursi = "";
        for (size_t i = 0; i < trx.tempatDuduk.size(); i++)
        {
            daftarKursi += trx.tempatDuduk[i];
            if (i < trx.tempatDuduk.size() - 1)
                daftarKursi += ",";
        }
        if (daftarKursi.empty())
            daftarKursi = "-";

        cout << "| " << left << setw(6) << trx.idTransaksi
             << "| " << left << setw(12) << trx.tanggal
             << "| " << left << setw(7) << trx.jam
             << "| " << left << setw(7) << trx.idFilm
             << "| " << left << setw(14) << daftarKursi
             << "| " << right << setw(6) << trx.jumlahTiket
             << "| " << left << setw(7) << (trx.idMakanan.empty() ? "-" : trx.idMakanan)
             << "| " << right << setw(6) << trx.jumlahMakanan
             << " |" << endl;

        totalTiketTerjual += trx.jumlahTiket;
        totalFnBTerjual += trx.jumlahMakanan;
    }

    cout << "+" << string(84, '-') << "+" << endl;
    cout << GREEN << BOLD;
    cout << " Total Transaksi      : " << riwayatTransaksi.size() << " transaksi" << endl;
    cout << " Total Tiket Terjual  : " << totalTiketTerjual << " tiket" << endl;
    cout << " Total Item F&B       : " << totalFnBTerjual << " item" << RESET << endl;
}

void prosesTotalPendapatan()
{
    tampilkanHeader("LAPORAN TOTAL PENDAPATAN", 54);

    if (riwayatTransaksi.empty())
    {
        cout << YELLOW << " [i] Belum ada data transaksi yang tercatat." << RESET << endl;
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

    cout << "| " << left << setw(30) << "Kategori Pendapatan"
         << "| " << right << setw(18) << "Nominal (Rp)" << " |" << endl;
    cout << "+" << string(52, '-') << "+" << endl;

    cout << "| " << left << setw(30) << "Pendapatan Tiket Bioskop"
         << "| " << right << setw(18) << pendapatanTiket << " |" << endl;

    cout << "| " << left << setw(30) << "Pendapatan Makanan & Minuman"
         << "| " << right << setw(18) << pendapatanMakanan << " |" << endl;

    cout << "+" << string(52, '-') << "+" << endl;
    cout << GREEN << BOLD;
    cout << "| " << left << setw(30) << "TOTAL KESELURUHAN"
         << "| " << right << setw(18) << grandTotal << " |" << endl;
    cout << RESET << "+" << string(52, '=') << "+" << endl;
}

// ==========================================
// PROGRAM UTAMA
// ==========================================
int main()
{
    menuAdmin();
    return 0;
}
