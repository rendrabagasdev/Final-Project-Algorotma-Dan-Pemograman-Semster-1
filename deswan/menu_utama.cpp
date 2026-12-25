#pragma once
#include "../ardan/transaksi.cpp"
#include "../Roy/makan_minum.cpp"
#include "../rendra/menu_admin.cpp"

using namespace std;

void menuPengunjung()
{
    int pilihan = 0;
    while (true)
    {
        clearScreen();
        cout << "==============================================================\n";
        cout << "                      MENU PENGUNJUNG                         \n";
        cout << "==============================================================\n";
        cout << "1. Lihat Daftar Film\n";
        cout << "2. Pembelian Tiket\n";
        cout << "3. Makanan dan Minuman\n";
        cout << "4. Pembayaran\n";
        cout << "5. Cek Denah Kursi\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "--------------------------------------------------------------\n";
        cout << "Masukkan pilihan: ";

        if (!bacaAngka(pilihan))
        {
            cout << "[!] Input harus berupa angka.\n";
            jedaMenu();
            continue;
        }

        switch (pilihan)
        {
        case 1:
            tampilkanDaftarFilm();
            break;
        case 2:
            fiturBeliTiket();
            break;
        case 3:
            fiturBeliFnB();
            break;
        case 4:
            fiturPembayaran();
            break;
        case 5:
            cekDenahKursi();
            break;
        case 0:
            if (!pesananKosong(pesananAktif))
            {
                if (!konfirmasi("Batalkan pesanan dan kembali ke menu utama?"))
                {
                    break;
                }
                resetPesanan(pesananAktif);
            }
            return;
        default:
            cout << "[!] Pilihan tidak tersedia.\n";
            jedaMenu();
        }
    }
}

void menuUtama()
{
    int pilihan = 0;
    while (true)
    {
        clearScreen();
        cout << "========================================\n";
        cout << "             ABSOLUTE CINEMA            \n";
        cout << "========================================\n";
        cout << "              MENU UTAMA                \n";
        cout << "----------------------------------------\n";
        cout << " [1] Menu Pengunjung                    \n";
        cout << " [2] Menu Admin                         \n";
        cout << " [0] Keluar                             \n";
        cout << "========================================\n";
        cout << " Masukkan pilihan: ";

        if (!bacaAngka(pilihan))
        {
            cout << "[!] Input tidak valid. Masukkan angka.\n";
            jedaMenu();
            continue;
        }

        switch (pilihan)
        {
        case 1:
            menuPengunjung();
            break;
        case 2:
            menuAdmin();
            break;
        case 0:
            clearScreen();
            cout << "========================================\n";
            cout << "       TERIMA KASIH TELAH BERKUNJUNG    \n";
            cout << "             ABSOLUTE CINEMA            \n";
            cout << "========================================\n";
            return;
        default:
            cout << "[!] Pilihan tidak tersedia.\n";
            jedaMenu();
        }
    }
}
