#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>

using namespace std;

#include "universal.cpp"

void tampilkanHeader(string judul)
{
    clearScreen();
    cout << CYAN << BOLD;
    cout << "+======================================+" << endl;
    cout << "| " << judul;
    int sisaSpasi = 36 - judul.length();
    for (int i = 0; i < sisaSpasi; i++)
        cout << " ";
    cout << " |" << endl;
    cout << "+======================================+" << RESET << endl;
}

// ==========================================
// DEKLARASI FUNGSI FITUR (DIISI MENYUSUL)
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
        tampilkanHeader("PANEL MENU ADMIN");

        // Tampilkan pesan error dari iterasi sebelumnya (jika ada)
        if (!pesanError.empty())
        {
            cout << RED << " [!] " << pesanError << RESET << endl;
            cout << "+--------------------------------------+" << endl;
            pesanError = ""; // Reset pesan error
        }

        cout << "|  " << YELLOW << "[1]" << RESET << " Rekap Penjualan                 |" << endl;
        cout << "|  " << YELLOW << "[2]" << RESET << " Total Pendapatan                |" << endl;
        cout << "|  " << YELLOW << "[3]" << RESET << " Kembali Ke Menu Utama           |" << endl;
        cout << "+--------------------------------------+" << endl;

        // 2. Input Pilihan
        cout << BOLD << " >> Masukkan pilihan (1-3): " << RESET;
        if (!(cin >> pilihan))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pesanError = "Input Tidak Valid! Harap masukkan angka.";
            continue; // Ulangi loop & tampilkan pesan error di atas menu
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
            break; // Keluar dari loop Menu Admin
        }
        else
        {
            pesanError = "Input Tidak Valid! Pilih angka 1 - 3.";
            continue; // Ulangi loop & tampilkan pesan error di atas menu
        }

        // 4. Konfirmasi Kembali Ke Menu Admin (Hanya untuk pilihan 1 & 2)
        cout << "\n+--------------------------------------+" << endl;
        while (true)
        {
            cout << BOLD << " >> Kembali Ke Menu Admin? (Ya/Tidak): " << RESET;
            cin >> kembali;

            if (kembali == "Ya" || kembali == "ya" || kembali == "YA")
            {
                break; // Kembali ke loop utama (layar akan di-cls otomatis)
            }
            else if (kembali == "Tidak" || kembali == "tidak" || kembali == "TIDAK")
            {
                menuUtama();
                return; // Keluar sepenuhnya dari fungsi menuAdmin()
            }
            else
            {
                cout << RED << " [!] Ketik 'Ya' atau 'Tidak'." << RESET << endl;
            }
        }
    }
}

// ==========================================
// DEFINISI FUNGSI FITUR (DIISI MENYUSUL)
// ==========================================
void menuUtama()
{
    tampilkanHeader("MENU UTAMA");
    cout << GREEN << " [i] Berpindah ke halaman Menu Utama..." << RESET << endl;
    // TODO: Panggil atau isi kode Menu Utama di sini nanti
}

void prosesRekapPenjualan()
{
    tampilkanHeader("REKAP PENJUALAN");
    cout << " Data rekap penjualan akan tampil di sini." << endl;
    // TODO: Isi proses perhitungan & tampilan Rekap Penjualan di sini nanti
}

void prosesTotalPendapatan()
{
    tampilkanHeader("TOTAL PENDAPATAN");
    cout << " Data total pendapatan akan tampil di sini." << endl;
    // TODO: Isi proses perhitungan & tampilan Total Pendapatan di sini nanti
}

// ==========================================
// PROGRAM UTAMA
// ==========================================
int main()
{
    menuAdmin();
    return 0;
}
