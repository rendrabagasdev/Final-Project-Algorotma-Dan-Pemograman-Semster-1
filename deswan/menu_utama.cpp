#pragma once
#include <iostream>
#include "../data/universal.cpp"

using namespace std;

void menuPengunjung();
void menuAdmin();
void tampilkanDaftarFilm();

void menuPengunjung()
{
    int pilihan = 0;

menu_pengunjung:
    clearScreen();
    cout << "==============================================================\n";
    cout << "                      MENU PENGUNJUNG                         \n";
    cout << "==============================================================\n";
    cout << "1. Lihat Daftar Film\n";
    cout << "2. Pembelian Tiket\n";
    cout << "3. Makanan dan Minuman\n";
    cout << "4. Pembayaran\n";
    cout << "0. Kembali ke Menu Utama\n";
    cout << "--------------------------------------------------------------\n";
    cout << "Masukkan pilihan: ";

    if (!bacaAngka(pilihan))
    {
        cout << "[!] Input harus berupa angka.\n";
        jedaMenu();
        goto menu_pengunjung;
    }

    if (pilihan == 1)
    {
        tampilkanDaftarFilm();
        goto menu_pengunjung;
    }
    else if (pilihan == 2)
    {
        fiturBeliTiket();
        goto menu_pengunjung;
    }
    else if (pilihan == 3)
    {
        fiturBeliFnB();
        goto menu_pengunjung;
    }
    else if (pilihan == 4)
    {
        fiturPembayaran();
        goto menu_pengunjung;
    }
    else if (pilihan == 0)
    {
        return;
    }
    else
    {
        cout << "[!] Pilihan tidak tersedia.\n";
        jedaMenu();
        goto menu_pengunjung;
    }
}

void menuUtama()
{
    int pilihan = 0;

menu_awal:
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
        goto menu_awal;
    }

    if (pilihan == 1)
    {
        menuPengunjung();
        goto menu_awal;
    }
    else if (pilihan == 2)
    {
        menuAdmin();
        goto menu_awal;
    }
    else if (pilihan == 0)
    {
        clearScreen();
        cout << "========================================\n";
        cout << "       TERIMA KASIH TELAH BERKUNJUNG    \n";
        cout << "             ABSOLUTE CINEMA            \n";
        cout << "========================================\n";
        return;
    }
    else
    {
        cout << "[!] Pilihan tidak tersedia.\n";
        jedaMenu();
        goto menu_awal;
    }
}