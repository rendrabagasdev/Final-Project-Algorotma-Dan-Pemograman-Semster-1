#pragma once
#include "../jordy/daftar_film.cpp"
#include "../data/data_transaksi.cpp"

using namespace std;

const char barisAkhir = 'C';
const char kolomAkhir = '5';

bool isFormatKursiValid(string kodeKursi)
{
    if (kodeKursi.length() != 2)
    {
        return false;
    }
    char baris = kodeKursi[0];
    char kolom = kodeKursi[1];
    return (baris >= 'A' && baris <= barisAkhir && kolom >= '1' && kolom <= kolomAkhir);
}

bool isKursiDipilihSementara(const vector<string> &kursiSementara, string kodeKursi)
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

int tampilkanDenahKursi(string idFilm, const vector<string> &kursiSementara)
{
    const DetailFilm &film = daftarFilm.at(idFilm);
    cout << film.judul << " | " << getLabelStudioFilm(idFilm) << " | " << film.jamTayang << "\n";
    int tersedia = 0;
    cout << "+============================================================+\n";
    cout << "                       PILIHAN KURSI                          \n";
    cout << "                   [ LAYAR BIOSKOP DISINI ]                   \n";
    cout << "+============================================================+\n";

    for (char baris = 'A'; baris <= barisAkhir; baris++)
    {
        cout << "  ";
        for (char kolom = '1'; kolom <= kolomAkhir; kolom++)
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
    cout << "Kursi tersedia: " << tersedia << "\n";
    return tersedia;
}

void cekDenahKursi()
{
    string idFilm = pilihFilm();
    if (idFilm.empty())
    {
        return;
    }
    clearScreen();
    vector<string> pilihan;
    if (idFilm == pesananAktif.idFilm)
    {
        pilihan = pesananAktif.tempatDuduk;
    }
    tampilkanDenahKursi(idFilm, pilihan);
    jedaMenu();
}
