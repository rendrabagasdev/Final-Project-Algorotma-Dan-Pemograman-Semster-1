#ifndef ARDAN_TRANSAKSI_CPP
#define ARDAN_TRANSAKSI_CPP

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "../data/universal.cpp"
#include "../data/data_film.cpp"
#include "../data/data_pesanan.cpp"
#include "../data/data_transaksi.cpp"

using namespace std;

inline bool isFormatKursiValid(const string &kodeKursi)
{
    if (kodeKursi.length() != 2)
    {
        return false;
    }
    char baris = kodeKursi[0];
    char kolom = kodeKursi[1];
    return (baris >= 'A' && baris <= 'C' && kolom >= '1' && kolom <= '5');
}

inline bool isKursiDipilihSementara(const vector<string> &kursiSementara, const string &kodeKursi)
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

inline int tampilkanDenahKursi(const string &idFilm, const vector<string> &kursiSementara)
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
            string kode;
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

inline void fiturBeliTiket()
{
    resetPesanan(pesananAktif);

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
                resetPesanan(pesananAktif);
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

    if (!pilihTiketPesanan(pesananAktif, idFilm, kursiDipilih))
    {
        resetPesanan(pesananAktif);
        cout << "[!] Gagal menyimpan pesanan tiket.\n";
        jedaMenu();
        return;
    }

    int totalBayar = hitungTotalPesanan(pesananAktif);

    clearScreen();
    cout << "+============================================================+\n";
    cout << "                RINGKASAN PESANAN TIKET                       \n";
    cout << "+============================================================+\n";
    cout << "Film          : [" << idFilm << "] " << daftarFilm.at(idFilm).judul << "\n";
    cout << "Studio        : " << getLabelStudioFilm(idFilm) << "\n";
    cout << "Jam Tayang    : " << daftarFilm.at(idFilm).jamTayang << "\n";
    cout << "Kursi         : ";
    for (size_t i = 0; i < kursiDipilih.size(); i++)
    {
        cout << kursiDipilih[i] << (i + 1 < kursiDipilih.size() ? ", " : "");
    }
    cout << "\n";
    cout << "Jumlah Tiket  : " << hitungJumlahTiket(pesananAktif) << "\n";
    cout << "Total Pesanan : Rp " << formatRupiah(totalBayar) << "\n";
    cout << "+------------------------------------------------------------+\n";

    char konfirmasi = 'n';
    cout << "Lanjut ke pembayaran transaksi? (y/n): ";
    cin >> konfirmasi;
    if (konfirmasi != 'y' && konfirmasi != 'Y')
    {
        resetPesanan(pesananAktif);
        cout << "[i] Pesanan dibatalkan. Kursi tidak dikunci.\n";
        jedaMenu();
        return;
    }

    int tunai = 0;
    cout << "Masukkan uang tunai : Rp ";
    while (!bacaAngka(tunai) || tunai < totalBayar)
    {
        cout << "[!] Uang tunai tidak valid atau kurang! Minimal Rp " << formatRupiah(totalBayar)
             << ". Masukkan lagi: Rp ";
    }

    Transaksi trxBaru;
    string pesanError;
    if (!prosesCheckoutPesanan(pesananAktif, tunai, getTanggalSekarang(), getJamSekarang(), trxBaru, pesanError))
    {
        cout << "[!] Transaksi gagal: " << pesanError << "\n";
        jedaMenu();
        return;
    }

    clearScreen();
    cout << "+============================================================+\n";
    cout << "                     STRUK TRANSAKSI TIKET                    \n";
    cout << "+============================================================+\n";
    cout << "Kode Transaksi : " << trxBaru.idTransaksi << "\n";
    cout << "Tanggal / Jam  : " << trxBaru.tanggal << " " << trxBaru.jam << "\n";
    cout << "Film           : [" << trxBaru.detailPesanan.idFilm << "] "
         << daftarFilm.at(trxBaru.detailPesanan.idFilm).judul << "\n";
    cout << "Studio         : " << getLabelStudioFilm(trxBaru.detailPesanan.idFilm) << "\n";
    cout << "Kursi          : ";
    for (size_t i = 0; i < trxBaru.detailPesanan.tempatDuduk.size(); i++)
    {
        cout << trxBaru.detailPesanan.tempatDuduk[i]
             << (i + 1 < trxBaru.detailPesanan.tempatDuduk.size() ? ", " : "");
    }
    cout << "\n";
    cout << "+------------------------------------------------------------+\n";
    cout << "Total Bayar    : Rp " << formatRupiah(hitungGrandTotalTransaksi(trxBaru)) << "\n";
    cout << "Tunai          : Rp " << formatRupiah(trxBaru.uangTunai) << "\n";
    cout << "Kembalian      : Rp " << formatRupiah(trxBaru.kembalian) << "\n";
    cout << "+============================================================+\n";
}

#ifndef MAIN_UTAMA
int main()
{
    fiturBeliTiket();
    return 0;
}
#endif

#endif
