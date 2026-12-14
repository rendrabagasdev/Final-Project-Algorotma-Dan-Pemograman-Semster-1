#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "../data/universal.cpp"
#include "../data/data_makanan.cpp"
#include "../data/data_pesanan.cpp"
#include "../data/data_transaksi.cpp"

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
    for (size_t i = 0; i < pesanan.daftarFnB.size(); i++)
    {
        const PesananFnB &item = pesanan.daftarFnB[i];
        string label = "[" + item.idMakanan + "] " + getLabelMakanan(item.idMakanan) + " x" + intKeString(item.jumlah);
        cout << "  " << (i + 1) << ". " << left << setw(34) << label
             << "Rp " << right << setw(8) << formatRupiah(hitungSubtotalFnB(item)) << "\n";
    }
    cout << "Total Sementara: Rp " << formatRupiah(hitungTotalHargaFnB(pesanan)) << "\n";
    cout << "--------------------------------------------------------------\n";
}

int prosesPesanFnB(Pesanan &pesanan)
{
    int jumlahMenu = static_cast<int>(daftarMakanan.size());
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

    return hitungTotalHargaFnB(pesanan);
}

void fiturBeliFnBTerpisah(int &counterFnB)
{
    resetPesanan(pesananAktif); // Pastikan draft pesanan bersih sebelum transaksi baru
    int totalBayar = prosesPesanFnB(pesananAktif);

    if (pesananAktif.daftarFnB.empty())
    {
        resetPesanan(pesananAktif);
        return;
    }

    clearScreen();
    cout << "==============================================================\n";
    cout << "              RINGKASAN PESANAN MAKAN & MINUM                 \n";
    cout << "==============================================================\n";
    tampilkanKeranjangFnB(pesananAktif);

    char konfirmasi = 'n';
    cout << "Lanjut ke pembayaran transaksi? (y/n): ";
    cin >> konfirmasi;
    if (konfirmasi != 'y' && konfirmasi != 'Y')
    {
        resetPesanan(pesananAktif);
        cout << "[i] Pesanan dibatalkan dan tidak dicatat sebagai transaksi.\n";
        jedaMenu("Tekan Enter untuk kembali ke menu utama...");
        return;
    }

    clearScreen();
    cout << "==============================================================\n";
    cout << "                PEMBAYARAN MAKAN & MINUM                      \n";
    cout << "==============================================================\n";
    cout << "TOTAL BAYAR              : Rp " << formatRupiah(totalBayar) << "\n";

    int tunai = 0;
    cout << "Masukkan uang tunai      : Rp ";
    while (!bacaAngka(tunai) || tunai < totalBayar)
    {
        cout << "[!] Input tidak valid atau uang kurang! Minimal Rp " << formatRupiah(totalBayar)
             << ". Masukkan lagi: Rp ";
    }

    Transaksi trxBaru;
    string pesanError;
    if (!prosesCheckoutPesanan(pesananAktif, tunai, getTanggalSekarang(), getJamSekarang(), trxBaru, pesanError))
    {
        cout << "[!] Transaksi gagal: " << pesanError << "\n";
        jedaMenu("Tekan Enter untuk kembali ke menu utama...");
        return;
    }

    counterFnB++;

    clearScreen();
    cout << "==============================================================\n";
    cout << "                    STRUK MAKAN & MINUM                       \n";
    cout << "==============================================================\n";
    cout << "Kode Transaksi : " << trxBaru.idTransaksi << "\n";
    cout << "Tanggal / Jam  : " << trxBaru.tanggal << " " << trxBaru.jam << "\n";
    cout << "Item           :\n";
    for (size_t i = 0; i < trxBaru.detailPesanan.daftarFnB.size(); i++)
    {
        const PesananFnB &item = trxBaru.detailPesanan.daftarFnB[i];
        string label = "[" + item.idMakanan + "] " + getLabelMakanan(item.idMakanan) + " x" + intKeString(item.jumlah);
        cout << "  - " << left << setw(36) << label
             << "Rp " << right << setw(8) << formatRupiah(hitungSubtotalFnB(item)) << "\n";
    }
    cout << "--------------------------------------------------------------\n";
    cout << left << setw(15) << "Total Bayar" << ": Rp " << formatRupiah(hitungGrandTotalTransaksi(trxBaru)) << "\n";
    cout << left << setw(15) << "Tunai" << ": Rp " << formatRupiah(trxBaru.uangTunai) << "\n";
    cout << left << setw(15) << "Kembalian" << ": Rp " << formatRupiah(trxBaru.kembalian) << "\n";
    cout << "==============================================================\n";
    cout << "          Terima kasih atas pembelian Anda!                   \n";
    cout << "==============================================================\n";

    jedaMenu("Tekan Enter untuk kembali ke menu utama...");
}

#if !defined(MAIN_UTAMA) && !defined(TRANSAKSI_MANDIRI)
int main() {
    int counterFnB = 1;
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
            fiturBeliFnBTerpisah(counterFnB);
        }
        else if (pilihan != 3)
        {
            cout << "[!] Pilihan tidak valid.\n";
            jedaMenu();
        }
    } while (pilihan != 3);

    return 0;
}
#endif
