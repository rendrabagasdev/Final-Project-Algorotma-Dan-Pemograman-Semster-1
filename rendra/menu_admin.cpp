#include <iostream>
#include <string>
#include <limits>

using namespace std;

// ==========================================
// DEKLARASI FUNGSI FITUR (DIISI MENYUSUL)
// ==========================================
void menuUtama();
void prosesRekapPenjualan();
void prosesTotalPendapatan();

// ==========================================
// ALUR UTAMA MENU ADMIN (SESUAI FLOWCHART)
// ==========================================
void menuAdmin() {
    int pilihan;
    string kembali;

    while (true) {
        // 1. Cetak Menu Admin
        cout << "\n===============================" << endl;
        cout << "          MENU ADMIN           " << endl;
        cout << "===============================" << endl;
        cout << "1. Rekap Penjualan" << endl;
        cout << "2. Total Pendapatan" << endl;
        cout << "3. Kembali Ke Menu Utama" << endl;
        cout << "-------------------------------" << endl;

        // 2. Input Pilihan
        cout << "Masukkan pilihan (1-3): ";
        if (!(cin >> pilihan)) {
            // Penanganan jika input bukan angka (misal huruf)
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n[!] Input Tidak Valid. Harap masukkan angka." << endl;
            continue; // Kembali ke Cetak Menu Admin
        }

        // 3. Percabangan Pilihan
        if (pilihan == 1) {
            prosesRekapPenjualan();
        } 
        else if (pilihan == 2) {
            prosesTotalPendapatan();
        } 
        else if (pilihan == 3) {
            menuUtama();
            break; // Keluar dari loop Menu Admin
        } 
        else {
            cout << "\n[!] Input Tidak Valid." << endl;
            continue; // Kembali ke Cetak Menu Admin
        }

        // 4. Konfirmasi Kembali Ke Menu Admin (Hanya berjalan setelah pilihan 1 atau 2)
        while (true) {
            cout << "\nKembali Ke Menu Admin? (Ya/Tidak): ";
            cin >> kembali;

            if (kembali == "Ya" || kembali == "ya" || kembali == "YA") {
                break; // Keluar dari konfirmasi, lanjut ulangi loop Menu Admin
            } 
            else if (kembali == "Tidak" || kembali == "tidak" || kembali == "TIDAK") {
                menuUtama();
                return; // Langsung keluar sepenuhnya dari fungsi menuAdmin()
            } 
            else {
                cout << "[!] Pilihan tidak dikenali. Ketik 'Ya' atau 'Tidak'." << endl;
            }
        }
    }
}

// ==========================================
// DEFINISI FUNGSI FITUR (TEMPAT PENGEMBANGAN)
// ==========================================
void menuUtama() {
    // TODO: Panggil atau isi kode Menu Utama di sini nanti
    cout << "\n[Sistem berpindah ke Menu Utama...]" << endl;
}

void prosesRekapPenjualan() {
    // TODO: Isi proses perhitungan & tampilan Rekap Penjualan di sini nanti
    cout << "\n--- REKAP PENJUALAN ---" << endl;
    cout << "(Data rekap penjualan menyusul)" << endl;
}

void prosesTotalPendapatan() {
    // TODO: Isi proses perhitungan & tampilan Total Pendapatan di sini nanti
    cout << "\n--- TOTAL PENDAPATAN ---" << endl;
    cout << "(Data total pendapatan menyusul)" << endl;
}