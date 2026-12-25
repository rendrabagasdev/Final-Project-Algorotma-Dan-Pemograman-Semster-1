#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "../data/universal.cpp"
#include "../data/data_film.cpp"

using namespace std;

void tampilkanDaftarFilm(bool tunggu = true)
{
    clearScreen();
    cout << "=====================================================================================\n";
    cout << "                              DAFTAR FILM SEDANG TAYANG                              \n";
    cout << "                                   ABSOLUTE CINEMA                                   \n";
    cout << "=====================================================================================\n";

    if (daftarFilm.empty())
    {
        cout << "\n  [!] Belum ada data film yang tersedia saat ini.\n";
        cout << "\n=====================================================================================\n";
        if (tunggu)
        {
            jedaMenu();
        }
        return;
    }

    cout << left
         << setw(6)  << "ID"
         << setw(20) << "Judul Film"
         << setw(20) << "Genre"
         << setw(10) << "Durasi"
         << setw(8)  << "Jam"
         << setw(22) << "Studio"
         << "Harga\n";
    cout << "-------------------------------------------------------------------------------------\n";

    for (const auto &item : daftarFilm)
    {
        string idFilm = item.first;
        const DetailFilm &film = item.second;
        string studioLabel = getLabelStudioFilm(idFilm);
        long long harga = getHargaFilm(idFilm);

        cout << left
             << setw(6)  << idFilm
             << setw(20) << film.judul
             << setw(20) << film.genre
             << setw(10) << (to_string(film.durasiMenit) + " mnt")
             << setw(8)  << film.jamTayang
             << setw(22) << studioLabel
             << "Rp " << formatRupiah(harga) << "\n";
    }

    cout << "=====================================================================================\n";
    if (tunggu)
    {
        jedaMenu("Tekan Enter untuk kembali ke menu...");
    }
}

string pilihFilm()
{
    tampilkanDaftarFilm(false);
    if (daftarFilm.empty())
    {
        jedaMenu();
        return "";
    }
    while (true)
    {
        cout << "Pilih ID film (contoh F01, atau 0 untuk batal): ";
        string idFilm = keHurufBesar(bacaTeks());
        if (idFilm == "0")
        {
            return "";
        }
        if (daftarFilm.find(idFilm) != daftarFilm.end())
        {
            return idFilm;
        }
        cout << "[!] ID film tidak ditemukan.\n";
    }
}
