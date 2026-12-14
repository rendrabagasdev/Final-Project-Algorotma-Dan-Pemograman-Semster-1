#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <limits>
#include "../data/data_makanan.cpp"
#include "../data/data_pesanan.cpp"

using namespace std;

// Pengganti to_string() agar kompatibel dengan semua versi C++
string intKeString(int angka)
{
    ostringstream oss;
    oss << angka;
    return oss.str();
}

void clearScreenFnB()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void jedaMenuFnB(const string &pesan = "Tekan Enter untuk kembali...")
{
    cout << "\n"
         << pesan;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string formatRupiahFnB(int angka)
{
    string s = intKeString(angka);
    int pos = static_cast<int>(s.length()) - 3;
    while (pos > 0)
    {
        s.insert(pos, ".");
        pos -= 3;
    }
    return s;
}

string formatKodeFnB(const string &prefix, int nomor)
{
    ostringstream oss;
    oss << prefix << "-" << setw(3) << setfill('0') << nomor;
    return oss.str();
}

void tampilkanMenuFnB()
{
    cout << "==============================================================\n";
    cout << "                MENU MAKANAN & MINUMAN (F&B)                  \n";
    cout << "==============================================================\n";
    cout << left << setw(4) << "No" << "| "
         << setw(6) << "ID" << "| "
         << setw(25) << "Nama Menu" << "| Harga\n";
    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < JUMLAH_MAKANAN; i++)
    {
        cout << left << setw(4) << (i + 1) << "| "
             << setw(6) << Makanan[i].idMakanan << "| "
             << setw(25) << Makanan[i].namaMakanan << "| Rp "
             << formatRupiahFnB(Makanan[i].harga) << "\n";
    }
    cout << "--------------------------------------------------------------\n";
    cout << "0   | Kembali / Selesai Pilih F&B\n";
    cout << "--------------------------------------------------------------\n";
}

int prosesPesanFnB(vector<PesananFnB> &keranjang)
{
    int totalFnB = 0;
    char lagi = 'n';

    do
    {
        clearScreenFnB();
        tampilkanMenuFnB();

        if (!keranjang.empty())
        {
            cout << "Keranjang saat ini: Rp " << formatRupiahFnB(totalFnB) << "\n";
            cout << "--------------------------------------------------------------\n";
        }

        int pilih;
        cout << "Pilih nomor menu (1-" << JUMLAH_MAKANAN << ", atau 0 untuk kembali): ";
        cin >> pilih;

        while (pilih < 0 || pilih > JUMLAH_MAKANAN)
        {
            cout << "[!] Pilihan tidak valid. Pilih (0-" << JUMLAH_MAKANAN << "): ";
            cin >> pilih;
        }

        if (pilih == 0)
        {
            break;
        }

        int qty;
        cout << "Jumlah porsi (0 untuk batal item ini): ";
        cin >> qty;
        while (qty < 0)
        {
            cout << "[!] Jumlah tidak boleh negatif. Masukkan lagi: ";
            cin >> qty;
        }

        if (qty > 0)
        {
            const DetailMakanan &item = Makanan[pilih - 1];
            int subtotal = item.harga * qty;
            totalFnB += subtotal;

            bool sudahAda = false;
            for (size_t i = 0; i < keranjang.size(); i++)
            {
                if (keranjang[i].idMakanan == item.idMakanan)
                {
                    keranjang[i].jumlah += qty;
                    keranjang[i].subtotal += subtotal;
                    sudahAda = true;
                    break;
                }
            }
            if (!sudahAda)
            {
                PesananFnB baru = {item.idMakanan, item.namaMakanan, qty, subtotal};
                keranjang.push_back(baru);
            }
        }

        cout << "Tambah makan/minum lagi? (y/n): ";
        cin >> lagi;
    } while (lagi == 'y' || lagi == 'Y');

    return totalFnB;
}

void fiturBeliFnBTerpisah(int &counterFnB)
{
    keranjangFnB.clear(); // Kosongkan keranjang sebelum transaksi baru dimulai
    int totalBayar = prosesPesanFnB(keranjangFnB);

    if (keranjangFnB.empty())
    {
        return;
    }

    clearScreenFnB();
    cout << "==============================================================\n";
    cout << "                PEMBAYARAN MAKAN & MINUM                      \n";
    cout << "==============================================================\n";
    cout << "TOTAL BAYAR              : Rp " << formatRupiahFnB(totalBayar) << "\n";

    int tunai;
    cout << "Masukkan uang tunai      : Rp ";
    cin >> tunai;
    while (tunai < totalBayar)
    {
        cout << "[!] Uang kurang! Minimal Rp " << formatRupiahFnB(totalBayar)
             << ". Masukkan lagi: Rp ";
        cin >> tunai;
    }

    int kembalian = tunai - totalBayar;
    string kodeTransaksi = formatKodeFnB("FNB", counterFnB++);

    clearScreenFnB();
    cout << "==============================================================\n";
    cout << "                    STRUK MAKAN & MINUM                       \n";
    cout << "==============================================================\n";
    cout << "Kode Transaksi : " << kodeTransaksi << "\n";
    cout << "Item           :\n";
    for (size_t i = 0; i < keranjangFnB.size(); i++)
    {
        string label = "[" + keranjangFnB[i].idMakanan + "] " + keranjangFnB[i].namaMakanan + " x" + intKeString(keranjangFnB[i].jumlah);
        cout << "  - " << left << setw(36) << label
             << "Rp " << right << setw(8) << formatRupiahFnB(keranjangFnB[i].subtotal) << "\n";
    }
    cout << "--------------------------------------------------------------\n";
    cout << left << setw(15) << "Total Bayar" << ": Rp " << formatRupiahFnB(totalBayar) << "\n";
    cout << left << setw(15) << "Tunai" << ": Rp " << formatRupiahFnB(tunai) << "\n";
    cout << left << setw(15) << "Kembalian" << ": Rp " << formatRupiahFnB(kembalian) << "\n";
    cout << "==============================================================\n";
    cout << "          Terima kasih atas pembelian Anda!                   \n";
    cout << "==============================================================\n";

    jedaMenuFnB("Tekan Enter untuk kembali ke menu utama...");
}

#if !defined(MAIN_UTAMA) && !defined(TRANSAKSI_MANDIRI)
int main() {
    int counterFnB = 1;
    int pilihan = 0;

    do
    {
        clearScreenFnB();
        cout << "==============================================================\n";
        cout << "              TEST MANDIRI - FITUR MAKAN & MINUM              \n";
        cout << "==============================================================\n";
        cout << "1. Lihat Daftar Menu\n";
        cout << "2. Beli Makan & Minum\n";
        cout << "3. Keluar\n";
        cout << "--------------------------------------------------------------\n";
        cout << "Pilih (1-3): ";
        cin >> pilihan;

        if (pilihan == 1)
        {
            clearScreenFnB();
            tampilkanMenuFnB();
            jedaMenuFnB();
        }
        else if (pilihan == 2)
        {
            fiturBeliFnBTerpisah(counterFnB);
        }
        else if (pilihan != 3)
        {
            cout << "[!] Pilihan tidak valid.\n";
            jedaMenuFnB();
        }
    } while (pilihan != 3);

    return 0;
}
#endif