#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "../data/universal.cpp"
#include "../data/data_film.cpp"
#include "../data/data_pesanan.cpp"
#include "../data/data_transaksi.cpp"
#include "../rendra/pembayaran.cpp"
#include "../yuni/cekdenahkursih.cpp"

using namespace std;

void fiturBeliTiket()
{
    string idFilm = pilihFilm();
    if (idFilm.empty())
    {
        return;
    }

    // Simpan pilihan sementara supaya batal tidak mengubah keranjang.
    vector<string> kursiDipilih;
    if (idFilm == pesananAktif.idFilm)
    {
        kursiDipilih = pesananAktif.tempatDuduk;
    }
    else if (!pesananAktif.tempatDuduk.empty() &&
             !konfirmasi("Ganti tiket " + pesananAktif.idFilm + " dengan " + idFilm + "?"))
    {
        return;
    }

    clearScreen();
    int kursiTersedia = tampilkanDenahKursi(idFilm, kursiDipilih);
    if (kursiTersedia == 0)
    {
        cout << "[!] Tidak ada kursi lain yang tersedia.\n";
        jedaMenu();
        return;
    }

    int jumlahTiket = 0;
    cout << "Jumlah tiket yang ingin ditambahkan (1-" << kursiTersedia << ", 0 untuk batal): ";
    while (!bacaAngka(jumlahTiket) || jumlahTiket < 0 || jumlahTiket > kursiTersedia)
    {
        cout << "[!] Masukkan angka 0-" << kursiTersedia << ": ";
    }
    if (jumlahTiket == 0)
    {
        return;
    }

    for (int i = 0; i < jumlahTiket; i++)
    {
        while (true)
        {
            cout << "Pilih kursi ke-" << (i + 1) << " (contoh A1, 0 untuk batal): ";
            string kode = keHurufBesar(bacaTeks());
            if (kode == "0")
            {
                return;
            }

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

    long long subtotalTiket = hitungTotalTiket(pesananAktif);

    clearScreen();
    cout << "+============================================================+\n";
    cout << "                RINGKASAN PESANAN TIKET                       \n";
    cout << "+============================================================+\n";
    cout << "Film           : [" << idFilm << "] " << daftarFilm.at(idFilm).judul << "\n";
    cout << "Studio         : " << getLabelStudioFilm(idFilm) << "\n";
    cout << "Jam Tayang     : " << daftarFilm.at(idFilm).jamTayang << "\n";
    cout << "Kursi          : ";
    for (int i = 0; i < (int)kursiDipilih.size(); i++)
    {
        cout << kursiDipilih[i] << (i + 1 < (int)kursiDipilih.size() ? ", " : "");
    }
    cout << "\n";
    cout << "Jumlah Tiket   : " << (int)pesananAktif.tempatDuduk.size() << "\n";
    cout << "Subtotal Tiket : Rp " << formatRupiah(subtotalTiket) << "\n";
    cout << "+------------------------------------------------------------+\n";

    if (konfirmasi("Lanjut ke pembayaran sekarang?"))
    {
        fiturPembayaran();
    }
    else
    {
        cout << "[i] Tiket tersimpan di keranjang. Anda bisa tambah F&B atau bayar nanti.\n";
        jedaMenu();
    }
}
