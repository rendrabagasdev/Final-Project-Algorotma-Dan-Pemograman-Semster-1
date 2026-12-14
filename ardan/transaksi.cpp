#define TRANSAKSI_MANDIRI
#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cctype>
#include "../data/data_film.cpp"
#include "../data/data_pesanan.cpp"
#include "../Roy/makan_minum.cpp"

using namespace std;

#ifndef FILM_DEFINED
#define FILM_DEFINED
const int BARIS = 5;
const int KOLOM = 5;

struct Film {
    string judul;
    string studio;
    string jam;
    int harga;
    char kursi[BARIS][KOLOM];
};

void inisialisasiKursi(Film& film) {
    for (int i = 0; i < BARIS; i++) {
        for (int j = 0; j < KOLOM; j++) {
            film.kursi[i][j] = 'O';
        }
    }
}

int hitungKursiKosong(const Film& film) {
    int kosong = 0;
    for (int i = 0; i < BARIS; i++) {
        for (int j = 0; j < KOLOM; j++) {
            if (film.kursi[i][j] == 'O') kosong++;
        }
    }
    return kosong;
}

void tampilkanDaftarFilm(const vector<Film>& listFilm, bool tampilOpsiKembali = false) {
    cout << "==============================================================\n";
    cout << "                    DAFTAR FILM HARI INI                      \n";
    cout << "==============================================================\n";
    cout << left << setw(3) << "No" << "| "
         << setw(22) << "Judul Film" << "| "
         << setw(10) << "Studio" << "| "
         << setw(6) << "Jam" << "| Harga\n";
    cout << "--------------------------------------------------------------\n";

    for (size_t i = 0; i < listFilm.size(); i++) {
        cout << left << setw(3) << (i + 1) << "| "
             << setw(22) << listFilm[i].judul << "| "
             << setw(10) << listFilm[i].studio << "| "
             << setw(6) << listFilm[i].jam << "| Rp "
             << formatRupiahFnB(listFilm[i].harga) << "\n";
    }
    if (tampilOpsiKembali) {
        cout << "--------------------------------------------------------------\n";
        cout << "0  | Kembali ke Menu Utama\n";
    }
    cout << "--------------------------------------------------------------\n";
}

void tampilkanDenahKursi(const Film& film) {
    cout << "==============================================================\n";
    cout << "             DENAH KURSI - " << film.studio
         << " (" << film.jam << ")\n";
    cout << "==============================================================\n";
    cout << "                  [   LAYAR BIOSKOP   ]\n\n";

    cout << "     ";
    for (int j = 1; j <= KOLOM; j++) {
        cout << j << "    ";
    }
    cout << "\n";

    for (int i = 0; i < BARIS; i++) {
        char hurufBaris = 'A' + i;
        cout << hurufBaris << "   ";
        for (int j = 0; j < KOLOM; j++) {
            cout << "[" << film.kursi[i][j] << "]  ";
        }
        cout << "\n";
    }
    cout << "\nKeterangan: [O] = Kosong  |  [X] = Terisi\n";
    cout << "--------------------------------------------------------------\n";
}
#endif

void fiturBeliTiket(vector<Film>& listFilm, int& counterTiket) {
    while (true) {
        clearScreenFnB();
        tampilkanDaftarFilm(listFilm, true);

        int pilihFilm;
        cout << "Pilih nomor film (1-" << listFilm.size() << ", atau 0 kembali ke menu): ";
        cin >> pilihFilm;

        while (pilihFilm < 0 || pilihFilm > static_cast<int>(listFilm.size())) {
            cout << "[!] Nomor film tidak valid. Pilih (0-" << listFilm.size() << "): ";
            cin >> pilihFilm;
        }

        if (pilihFilm == 0) {
            return;
        }

        Film& film = listFilm[pilihFilm - 1];

        clearScreenFnB();
        cout << ">> Sistem memilih: " << film.judul
             << " (" << film.studio << " - " << film.jam << ")\n\n";

        int sisaKursi = hitungKursiKosong(film);
        if (sisaKursi == 0) {
            cout << "[!] Maaf, semua kursi di " << film.studio << " sudah penuh.\n";
            jedaMenuFnB("Tekan Enter untuk memilih film lain...");
            continue;
        }

        tampilkanDenahKursi(film);

        int jumlahTiket;
        cout << "Jumlah tiket yang dibeli (ketik 0 untuk ganti film): ";
        cin >> jumlahTiket;

        while (jumlahTiket < 0 || jumlahTiket > sisaKursi) {
            cout << "[!] Jumlah tidak valid (tersisa " << sisaKursi
                 << " kursi, atau 0 untuk ganti film): ";
            cin >> jumlahTiket;
        }

        if (jumlahTiket == 0) {
            continue;
        }

        vector<string> kursiDipilih;
        vector<pair<int, int> > koordinatDipilih;
        bool batalGantiFilm = false;

        for (int i = 1; i <= jumlahTiket; i++) {
            string kode;
            while (true) {
                cout << "Masukkan kursi ke-" << i << " (contoh C3, atau 0 untuk ganti film): ";
                cin >> kode;

                if (kode == "0") {
                    for (size_t k = 0; k < koordinatDipilih.size(); k++) {
                        film.kursi[koordinatDipilih[k].first][koordinatDipilih[k].second] = 'O';
                    }
                    batalGantiFilm = true;
                    break;
                }

                if (kode.length() != 2) {
                    cout << "[!] Format salah. Gunakan huruf A-E diikuti angka 1-5.\n";
                    continue;
                }

                char barisChar = static_cast<char>(toupper(kode[0]));
                int baris = barisChar - 'A';
                int kolom = kode[1] - '1';

                if (baris < 0 || baris >= BARIS || kolom < 0 || kolom >= KOLOM) {
                    cout << "[!] Kode kursi di luar batas (A1-E5).\n";
                    continue;
                }

                if (film.kursi[baris][kolom] == 'X') {
                    cout << "[!] Kursi " << barisChar << kode[1]
                         << " sudah terisi. Pilih kursi lain!\n";
                    continue;
                }

                film.kursi[baris][kolom] = 'X';
                kursiDipilih.push_back(string(1, barisChar) + kode[1]);
                koordinatDipilih.push_back(make_pair(baris, kolom));
                break;
            }

            if (batalGantiFilm) {
                break;
            }
        }

        if (batalGantiFilm) {
            continue;
        }

        char beliMakan;
        cout << "\nApakah ingin sekalian membeli makanan/minuman? (y/n): ";
        cin >> beliMakan;

        keranjangFnB.clear();
        int totalFnB = 0;
        if (beliMakan == 'y' || beliMakan == 'Y') {
            totalFnB = prosesPesanFnB(keranjangFnB);
        }

        int subtotalTiket = jumlahTiket * film.harga;
        int totalBayar = subtotalTiket + totalFnB;

        clearScreenFnB();
        cout << "==============================================================\n";
        cout << "                    RINCIAN PEMBAYARAN                        \n";
        cout << "==============================================================\n";
        cout << "Film                     : " << film.judul << " (" << film.studio << ")\n";
        cout << "Subtotal Tiket (" << jumlahTiket << "x)      : Rp "
             << formatRupiahFnB(subtotalTiket) << "\n";
        if (totalFnB > 0) {
            cout << "Subtotal F&B             : Rp " << formatRupiahFnB(totalFnB) << "\n";
        }
        cout << "--------------------------------------------------------------\n";
        cout << "TOTAL BAYAR              : Rp " << formatRupiahFnB(totalBayar) << "\n";

        int tunai;
        cout << "Masukkan uang tunai      : Rp ";
        cin >> tunai;
        while (tunai < totalBayar) {
            cout << "[!] Uang kurang! Minimal Rp " << formatRupiahFnB(totalBayar)
                 << ". Masukkan lagi: Rp ";
            cin >> tunai;
        }

        int kembalian = tunai - totalBayar;
        string kodeTransaksi = formatKodeFnB("BSK", counterTiket++);

        clearScreenFnB();
        cout << "==============================================================\n";
        cout << "                  STRUK TIKET BIOSKOP                         \n";
        cout << "==============================================================\n";
        cout << "Kode Transaksi : " << kodeTransaksi << "\n";
        cout << "Film           : " << film.judul << "\n";
        cout << "Studio / Jam   : " << film.studio << " / " << film.jam << "\n";
        cout << "Kursi          : ";
        for (size_t i = 0; i < kursiDipilih.size(); i++) {
            cout << kursiDipilih[i];
            if (i + 1 < kursiDipilih.size()) cout << ", ";
        }
        cout << "\n";

        if (!keranjangFnB.empty()) {
            cout << "--------------------------------------------------------------\n";
            cout << "Makan & Minum  :\n";
            for (size_t i = 0; i < keranjangFnB.size(); i++) {
                string label = "[" + keranjangFnB[i].idMakanan + "] " + keranjangFnB[i].namaMakanan + " x" + intKeString(keranjangFnB[i].jumlah);
                cout << "  - " << left << setw(36) << label
                     << "Rp " << right << setw(8) << formatRupiahFnB(keranjangFnB[i].subtotal) << "\n";
            }
        }

        cout << "--------------------------------------------------------------\n";
        cout << left << setw(15) << "Total Bayar" << ": Rp " << formatRupiahFnB(totalBayar) << "\n";
        cout << left << setw(15) << "Tunai" << ": Rp " << formatRupiahFnB(tunai) << "\n";
        cout << left << setw(15) << "Kembalian" << ": Rp " << formatRupiahFnB(kembalian) << "\n";
        cout << "==============================================================\n";
        cout << "       Terima kasih! Selamat menonton film Anda.             \n";
        cout << "==============================================================\n";

        jedaMenuFnB("Tekan Enter untuk kembali ke menu utama...");
        return;
    }
}

#ifndef MAIN_UTAMA
int main() {
    vector<Film> listFilm;
    Film f1 = {"Agak Laen",          "Studio 1", "14:00", 40000, {}};
    Film f2 = {"Avengers: Doomsday", "Studio 2", "16:30", 50000, {}};
    Film f3 = {"Jumbo",              "Studio 3", "19:00", 45000, {}};

    inisialisasiKursi(f1);
    inisialisasiKursi(f2);
    inisialisasiKursi(f3);

    listFilm.push_back(f1);
    listFilm.push_back(f2);
    listFilm.push_back(f3);

    int counterTiket = 1;
    int pilihan = 0;

    do {
        clearScreenFnB();
        cout << "==============================================================\n";
        cout << "            TEST MANDIRI - TRANSAKSI TIKET BIOSKOP            \n";
        cout << "==============================================================\n";
        cout << "1. Beli Tiket (+ Opsi Makan & Minum)\n";
        cout << "2. Keluar\n";
        cout << "--------------------------------------------------------------\n";
        cout << "Pilih (1-2): ";
        cin >> pilihan;

        if (pilihan == 1) {
            fiturBeliTiket(listFilm, counterTiket);
        }
    } while (pilihan != 2);

    return 0;
}
#endif