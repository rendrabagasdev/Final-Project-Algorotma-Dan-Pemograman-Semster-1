#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "../data/universal.cpp"
#include "../data/data_film.cpp"
#include "../data/data_pesanan.cpp"
#include "../data/data_transaksi.cpp"
#include "../rendra/pembayaran.cpp"

using namespace std;

bool isFormatKursiValid(string kodeKursi)
{
    if (kodeKursi.length() != 2)
    {
        return false;
    }
    char baris = kodeKursi[0];
    char kolom = kodeKursi[1];
    return (baris >= 'A' && baris <= 'C' && kolom >= '1' && kolom <= '5');
}

bool isKursiDipilihSementara(vector<string> kursiSementara, string kodeKursi)
{
    for (const auto &k : kursiSementara)
    {
        if (k == kodeKursi)
        {
            return true;
        }
    }
    return false;
}

int tampilkanDenahKursi(string idFilm, vector<string> kursiSementara)
{
    int tersedia = 0;
    cout << "+============================================================+\n";
    cout << "                       PILIHAN KURSI                          \n";
    cout << "                   [ LAYAR BIOSKOP DISINI ]                   \n";
    cout << "+============================================================+\n";

    for (char baris = 'A'; baris <= 'C'; baris++)
    {
        cout << "  ";
        for (char kolom = '1'; kolom <= '5'; kolom++)
        {
            string kode = "";
            kode += baris;
            kode += kolom;

            if (isKursiTerisi(idFilm, kode))
            {
                cout << "[XX]  ";
            }
            else if (isKursiDipilihSementara(kursiSementara, kode))
            {
                cout << "[**]  ";
            }
            else
            {
                cout << "[" << kode << "]  ";
                tersedia++;
            }
        }
        cout << "\n";
    }
    cout << "+------------------------------------------------------------+\n";
    cout << "Keterangan: [XX] Sudah Terjual (Transaksi) | [**] Pesanan Anda\n";
    cout << "+============================================================+\n";
    return tersedia;
}

void fiturBeliTiket()
{
    clearScreen();
    cout << "+============================================================+\n";
    cout << "                  Pembelian Tiket Bioskop                     \n";
    cout << "+============================================================+\n";
    cout << "                         DAFTAR FILM                          \n";
    cout << "+============================================================+\n";

    int nomor = 1;
    for (const auto &entry : daftarFilm)
    {
        cout << nomor << ". [" << entry.first << "] "
             << left << setw(18) << entry.second.judul
             << "| " << setw(20) << getLabelStudioFilm(entry.first)
             << " - Rp " << formatRupiah(getHargaFilm(entry.first)) << "\n";
        nomor++;
    }
    cout << "+============================================================+\n";

    string idFilm;
    while (true)
    {
        cout << "Pilih ID film (contoh F01, atau 0 untuk batal): ";
        if (!(cin >> idFilm))
        {
            return;
        }
        idFilm = keHurufBesar(idFilm);
        if (idFilm == "0")
        {
            return;
        }
        if (daftarFilm.find(idFilm) != daftarFilm.end())
        {
            break;
        }
        cout << "[!] ID film tidak ditemukan.\n";
    }

    clearScreen();
    vector<string> kursiDipilih;
    int kursiTersedia = tampilkanDenahKursi(idFilm, kursiDipilih);
    if (kursiTersedia == 0)
    {
        cout << "[!] Maaf, semua kursi untuk film ini sudah terjual.\n";
        jedaMenu();
        return;
    }

    int jumlahTiket = 0;
    cout << "Masukkan jumlah tiket (1-" << kursiTersedia << "): ";
    while (!bacaAngka(jumlahTiket) || jumlahTiket < 1 || jumlahTiket > kursiTersedia)
    {
        cout << "[!] Jumlah tiket tidak valid. Masukkan angka 1-" << kursiTersedia << ": ";
    }

    for (int i = 0; i < jumlahTiket; i++)
    {
        string kode;
        while (true)
        {
            cout << "Pilih kursi ke-" << (i + 1) << " (contoh A1): ";
            if (!(cin >> kode))
            {
                return;
            }
            kode = keHurufBesar(kode);

            if (!isFormatKursiValid(kode))
            {
                cout << "[!] Format kursi tidak valid. Gunakan A1-C5.\n";
                continue;
            }
            if (isKursiTerisi(idFilm, kode))
            {
                cout << "[!] Kursi " << kode << " sudah terisi oleh transaksi lain.\n";
                continue;
            }
            if (isKursiDipilihSementara(kursiDipilih, kode))
            {
                cout << "[!] Kursi " << kode << " sudah Anda pilih sebelumnya.\n";
                continue;
            }
            kursiDipilih.push_back(kode);
            break;
        }
    }

    pesananAktif.idFilm = idFilm;
    pesananAktif.tempatDuduk = kursiDipilih;

    int subtotalTiket = hitungTotalTiket(pesananAktif);

    clearScreen();
    cout << "+============================================================+\n";
    cout << "                RINGKASAN PESANAN TIKET                       \n";
    cout << "+============================================================+\n";
    cout << "Film           : [" << idFilm << "] " << daftarFilm[idFilm].judul << "\n";
    cout << "Studio         : " << getLabelStudioFilm(idFilm) << "\n";
    cout << "Jam Tayang     : " << daftarFilm[idFilm].jamTayang << "\n";
    cout << "Kursi          : ";
    for (int i = 0; i < (int)kursiDipilih.size(); i++)
    {
        cout << kursiDipilih[i] << (i + 1 < (int)kursiDipilih.size() ? ", " : "");
    }
    cout << "\n";
    cout << "Jumlah Tiket   : " << (int)pesananAktif.tempatDuduk.size() << "\n";
    cout << "Subtotal Tiket : Rp " << formatRupiah(subtotalTiket) << "\n";
    cout << "+------------------------------------------------------------+\n";

    char bayar = 'n';
    cout << "Lanjut ke pembayaran sekarang? (y/n): ";
    cin >> bayar;
    if (bayar == 'y' || bayar == 'Y')
    {
        fiturPembayaran();
    }
    else
    {
        cout << "[i] Tiket tersimpan di keranjang. Anda bisa tambah F&B atau bayar nanti.\n";
        jedaMenu();
    }
}
