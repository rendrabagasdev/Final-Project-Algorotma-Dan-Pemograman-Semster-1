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

void tampilkanKeranjangFnB(Pesanan pesanan)
{
    if (pesanan.daftarFnB.empty())
    {
        return;
    }

    cout << "Keranjang Pesanan (Belum Dibayar):\n";
    for (int i = 0; i < (int)pesanan.daftarFnB.size(); i++)
    {
        PesananFnB item = pesanan.daftarFnB[i];
        string label = "[" + item.idMakanan + "] " + getLabelMakanan(item.idMakanan) + " x" + to_string(item.jumlah);
        cout << "  " << (i + 1) << ". " << left << setw(34) << label
             << "Rp " << right << setw(8) << formatRupiah(hitungSubtotalFnB(item)) << "\n";
    }
    cout << "Total Sementara: Rp " << formatRupiah(hitungTotalFnB(pesanan)) << "\n";
    cout << "--------------------------------------------------------------\n";
}

int prosesPesanFnB(Pesanan &pesanan)
{
    int jumlahMenu = (int)daftarMakanan.size();
    char lagi = 'n';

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
                string idHapus;
                cout << "Masukkan ID item yang ingin dihapus (contoh M01): ";
                cin >> idHapus;
                idHapus = keHurufBesar(idHapus);
                if (hapusItemFnB(pesanan, idHapus))
                {
                    cout << "[i] Item " << idHapus << " berhasil dihapus dari pesanan.\n";
                }
                else
                {
                    cout << "[!] Item " << idHapus << " tidak ditemukan di keranjang.\n";
                }
            }
            cout << "Lanjut kelola pesanan? (y/n): ";
            cin >> lagi;
            continue;
        }

        int qty = 0;
        cout << "Jumlah porsi (0 untuk batal item ini): ";
        while (!bacaAngka(qty) || qty < 0)
        {
            cout << "[!] Jumlah tidak valid. Masukkan angka >= 0: ";
        }

        if (qty > 0)
        {
            string idTerpilih = getIdMakananByIndex(pilih);
            tambahItemFnB(pesanan, idTerpilih, qty);
        }

        cout << "Tambah/ubah makan & minum lagi? (y/n): ";
        cin >> lagi;
    } while (lagi == 'y' || lagi == 'Y');

    return hitungTotalFnB(pesanan);
}

void fiturBeliFnB()
{
    int totalBayar = prosesPesanFnB(pesananAktif);

    if (pesananAktif.daftarFnB.empty())
    {
        return;
    }

    clearScreen();
    cout << "==============================================================\n";
    cout << "              RINGKASAN PESANAN MAKAN & MINUM                 \n";
    cout << "==============================================================\n";
    tampilkanKeranjangFnB(pesananAktif);

    cout << "Subtotal F&B yang ditambahkan: Rp " << formatRupiah(totalBayar) << "\n";

    char bayar = 'n';
    cout << "Lanjut ke pembayaran sekarang? (y/n): ";
    cin >> bayar;
    if (bayar == 'y' || bayar == 'Y')
    {
        fiturPembayaran();
    }
    else
    {
        cout << "[i] Pesanan F&B tersimpan di keranjang. Anda bisa bayar di menu Pembayaran.\n";
        jedaMenu();
    }
}

void menuMakanMinum()
{
    int pilihan = 0;

    do
    {
        clearScreen();
        cout << "==============================================================\n";
        cout << "              TEST MANDIRI - FITUR MAKAN & MINUM              \n";
        cout << "==============================================================\n";
        cout << "1. Lihat Daftar Menu\n";
        cout << "2. Beli Makan & Minum\n";
        cout << "3. Keluar\n";
        cout << "--------------------------------------------------------------\n";
        cout << "Pilih (1-3): ";
        if (!bacaAngka(pilihan))
        {
            cout << "[!] Pilihan harus berupa angka.\n";
            jedaMenu();
            continue;
        }

        if (pilihan == 1)
        {
            clearScreen();
            tampilkanMenuFnB();
            jedaMenu();
        }
        else if (pilihan == 2)
        {
            fiturBeliFnB();
        }
        else if (pilihan != 3)
        {
            cout << "[!] Pilihan tidak valid.\n";
            jedaMenu();
        }
    } while (pilihan != 3);
}
