#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "../data/universal.cpp"
#include "../data/data_makanan.cpp"
#include "../data/data_pesanan.cpp"
#include "../data/data_transaksi.cpp"
#include "../rendra/pembayaran.cpp"

using namespace std;

void tampilkanMenuFnB()
{
    cout << "==============================================================\n";
    cout << "                MENU MAKANAN & MINUMAN (F&B)                  \n";
    cout << "==============================================================\n";
    cout << left << setw(4) << "No" << "| "
         << setw(6) << "ID" << "| "
         << setw(25) << "Nama Menu" << "| Harga\n";
    cout << "--------------------------------------------------------------\n";

    int nomor = 1;
    for (const auto &entry : daftarMakanan)
    {
        cout << left << setw(4) << nomor << "| "
             << setw(6) << entry.first << "| "
             << setw(25) << getLabelMakanan(entry.first) << "| Rp "
             << formatRupiah(entry.second.harga) << "\n";
        nomor++;
    }
    cout << "--------------------------------------------------------------\n";
    cout << "0   | Selesai Pilih / Kembali\n";
    cout << "--------------------------------------------------------------\n";
}

void tampilkanKeranjangFnB(const Pesanan &pesanan)
{
    if (pesanan.daftarFnB.empty())
    {
        return;
    }

    cout << "Keranjang Pesanan (Belum Dibayar):\n";
    for (int i = 0; i < (int)pesanan.daftarFnB.size(); i++)
    {
        const PesananFnB &item = pesanan.daftarFnB[i];
        string label = "[" + item.idMakanan + "] " + getLabelMakanan(item.idMakanan) + " x" + to_string(item.jumlah);
        cout << "  " << (i + 1) << ". " << left << setw(34) << label
             << "Rp " << right << setw(8) << formatRupiah(hitungSubtotalFnB(item)) << "\n";
    }
    cout << "Total Sementara: Rp " << formatRupiah(hitungTotalFnB(pesanan)) << "\n";
    cout << "--------------------------------------------------------------\n";
}

void prosesPesanFnB(Pesanan &pesanan)
{
    int jumlahMenu = (int)daftarMakanan.size();
    bool lagi;

    do
    {
        clearScreen();
        tampilkanMenuFnB();
        tampilkanKeranjangFnB(pesanan);

        int pilih = 0;
        cout << "Pilih nomor menu (1-" << jumlahMenu << ", 0 selesai, -1 hapus item): ";
        while (!bacaAngka(pilih) || pilih < -1 || pilih > jumlahMenu)
        {
            cout << "[!] Pilihan tidak valid. Pilih (-1 s/d " << jumlahMenu << "): ";
        }

        if (pilih == 0)
        {
            break;
        }

        if (pilih == -1)
        {
            if (pesanan.daftarFnB.empty())
            {
                cout << "[!] Keranjang pesanan masih kosong.\n";
            }
            else
            {
                cout << "Masukkan ID item yang ingin dihapus (contoh M01): ";
                string idHapus = keHurufBesar(bacaTeks());
                if (hapusItemFnB(pesanan, idHapus))
                {
                    cout << "[i] Item " << idHapus << " berhasil dihapus dari pesanan.\n";
                }
                else
                {
                    cout << "[!] Item " << idHapus << " tidak ditemukan di keranjang.\n";
                }
            }
            lagi = konfirmasi("Lanjut kelola pesanan?");
            continue;
        }

        int qty = 0;
        int sisa = batasPorsi - hitungJumlahFnB(pesanan);
        cout << "Jumlah porsi (maksimal " << sisa << ", 0 untuk batal): ";
        while (!bacaAngka(qty) || qty < 0 || qty > sisa)
        {
            cout << "[!] Maksimal " << batasPorsi << " porsi per pesanan. Masukkan 0-" << sisa << ": ";
        }

        if (qty > 0 && !tambahItemFnB(pesanan, getIdMakananByIndex(pilih), qty))
        {
            cout << "[!] Item tidak bisa ditambahkan.\n";
        }
        lagi = konfirmasi("Tambah/ubah makan & minum lagi?");
    } while (lagi);
}

void fiturBeliFnB()
{
    prosesPesanFnB(pesananAktif);

    if (pesananAktif.daftarFnB.empty())
    {
        return;
    }

    clearScreen();
    cout << "==============================================================\n";
    cout << "              RINGKASAN PESANAN MAKAN & MINUM                 \n";
    cout << "==============================================================\n";
    tampilkanKeranjangFnB(pesananAktif);

    if (konfirmasi("Lanjut ke pembayaran sekarang?"))
    {
        fiturPembayaran();
    }
    else
    {
        cout << "[i] Pesanan F&B tersimpan di keranjang. Anda bisa bayar di menu Pembayaran.\n";
        jedaMenu();
    }
}
