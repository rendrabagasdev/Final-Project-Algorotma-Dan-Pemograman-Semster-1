#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "../data/universal.cpp"
#include "../data/data_film.cpp"
#include "../data/data_makanan.cpp"
#include "../data/data_pesanan.cpp"
#include "../data/data_transaksi.cpp"

using namespace std;

void tampilkanRingkasanPesanan(const Pesanan &p)
{
    cout << "==============================================================\n";
    cout << "                      RINGKASAN PESANAN                       \n";
    cout << "==============================================================\n";

    if (!p.idFilm.empty() && !p.tempatDuduk.empty())
    {
        cout << "Film           : [" << p.idFilm << "] " << daftarFilm.at(p.idFilm).judul << "\n";
        cout << "Studio         : " << getLabelStudioFilm(p.idFilm) << "\n";
        cout << "Jam Tayang     : " << daftarFilm.at(p.idFilm).jamTayang << "\n";
        cout << "Kursi          : ";
        for (int i = 0; i < (int)p.tempatDuduk.size(); i++)
        {
            cout << p.tempatDuduk[i] << (i + 1 < (int)p.tempatDuduk.size() ? ", " : "");
        }
        cout << "\n";
        cout << "Jumlah Tiket   : " << (int)p.tempatDuduk.size() << " tiket\n";
        cout << "Subtotal Tiket : Rp " << formatRupiah(hitungTotalTiket(p)) << "\n";
    }

    if (!p.daftarFnB.empty())
    {
        if (!p.tempatDuduk.empty())
        {
            cout << "--------------------------------------------------------------\n";
        }
        cout << "Makan & Minum  :\n";
        for (int i = 0; i < (int)p.daftarFnB.size(); i++)
        {
            const PesananFnB &item = p.daftarFnB[i];
            string label = "[" + item.idMakanan + "] " + getLabelMakanan(item.idMakanan) + " x" + to_string(item.jumlah);
            cout << "  - " << left << setw(36) << label
                 << "Rp " << right << setw(8) << formatRupiah(hitungSubtotalFnB(item)) << "\n";
        }
        cout << "Subtotal F&B   : Rp " << formatRupiah(hitungTotalFnB(p)) << "\n";
    }

    cout << "==============================================================\n";
    cout << "TOTAL BAYAR    : Rp " << formatRupiah(hitungTotalPesanan(p)) << "\n";
    cout << "==============================================================\n";
}

void cetakStruk(const Transaksi &trx)
{
    clearScreen();
    cout << "==============================================================\n";
    cout << "                   STRUK TRANSAKSI BIOSKOP                    \n";
    cout << "==============================================================\n";
    cout << "Kode Transaksi : " << trx.idTransaksi << "\n";
    cout << "Tanggal / Jam  : " << trx.tanggal << " " << trx.jam << "\n";
    cout << "--------------------------------------------------------------\n";

    if (!trx.detailPesanan.tempatDuduk.empty())
    {
        cout << "Film           : [" << trx.detailPesanan.idFilm << "] " << trx.judulFilm << "\n";
        cout << "Studio         : " << trx.studioFilm << "\n";
        cout << "Kursi          : ";
        for (int i = 0; i < (int)trx.detailPesanan.tempatDuduk.size(); i++)
        {
            cout << trx.detailPesanan.tempatDuduk[i]
                 << (i + 1 < (int)trx.detailPesanan.tempatDuduk.size() ? ", " : "");
        }
        cout << "\n";
        cout << "Subtotal Tiket : Rp " << formatRupiah(trx.totalTiket) << "\n";
    }

    if (!trx.detailPesanan.daftarFnB.empty())
    {
        if (!trx.detailPesanan.tempatDuduk.empty())
        {
            cout << "--------------------------------------------------------------\n";
        }
        cout << "Makan & Minum  :\n";
        for (int i = 0; i < (int)trx.detailPesanan.daftarFnB.size(); i++)
        {
            const PesananFnB &item = trx.detailPesanan.daftarFnB[i];
            string label = "[" + item.idMakanan + "] " + getLabelMakanan(item.idMakanan) + " x" + to_string(item.jumlah);
            cout << "  - " << left << setw(36) << label
                 << "Rp " << right << setw(8) << formatRupiah(hitungSubtotalFnB(item)) << "\n";
        }
        cout << "Subtotal F&B   : Rp " << formatRupiah(trx.totalFnB) << "\n";
    }

    cout << "--------------------------------------------------------------\n";
    cout << left << setw(15) << "Total Bayar" << ": Rp " << formatRupiah(trx.totalBayar) << "\n";
    cout << left << setw(15) << "Tunai" << ": Rp " << formatRupiah(trx.uangTunai) << "\n";
    cout << left << setw(15) << "Kembalian" << ": Rp " << formatRupiah(trx.kembalian) << "\n";
    cout << "==============================================================\n";
    cout << "         Terima kasih telah berkunjung ke Bioskop!            \n";
    cout << "==============================================================\n";
}

void fiturPembayaran()
{
    if (pesananKosong(pesananAktif))
    {
        clearScreen();
        cout << "[!] Keranjang pesanan masih kosong. Silakan pilih tiket atau F&B terlebih dahulu.\n";
        jedaMenu();
        return;
    }

    if (!pesananAktif.tempatDuduk.empty() && getHargaFilm(pesananAktif.idFilm) <= 0)
    {
        cout << "[!] Film atau studio tidak tersedia. Tiket dibatalkan, F&B tetap disimpan.\n";
        pesananAktif.idFilm.clear();
        pesananAktif.tempatDuduk.clear();
        jedaMenu();
        return;
    }

    long long totalBayar = hitungTotalPesanan(pesananAktif);
    if (totalBayar <= 0)
    {
        cout << "[!] Total pembayaran tidak valid.\n";
        jedaMenu();
        return;
    }

    clearScreen();
    tampilkanRingkasanPesanan(pesananAktif);

    cout << "1. Bayar Sekarang\n";
    cout << "2. Batalkan & Kosongkan Pesanan\n";
    cout << "0. Kembali (Pesanan Tetap Disimpan)\n";
    cout << "--------------------------------------------------------------\n";

    int pilih = 0;
    cout << "Pilih aksi (0-2): ";
    while (!bacaAngka(pilih) || pilih < 0 || pilih > 2)
    {
        cout << "[!] Pilihan tidak valid. Pilih (0-2): ";
    }

    if (pilih == 0)
    {
        return;
    }

    if (pilih == 2)
    {
        resetPesanan(pesananAktif);
        cout << "[i] Pesanan dibatalkan dan keranjang dikosongkan.\n";
        jedaMenu();
        return;
    }

    long long tunai = 0;
    cout << "Masukkan uang tunai : Rp ";
    while (!bacaBilangan(tunai, LLONG_MAX) || tunai < totalBayar)
    {
        cout << "[!] Uang tunai tidak valid atau kurang! Minimal Rp " << formatRupiah(totalBayar)
             << ". Masukkan lagi: Rp ";
    }

    Transaksi trxBaru = simpanTransaksi(pesananAktif, tunai, getTanggalSekarang(), getJamSekarang());
    cetakStruk(trxBaru);
    jedaMenu();
}
