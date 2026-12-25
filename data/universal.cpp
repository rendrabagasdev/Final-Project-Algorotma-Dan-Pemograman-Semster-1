#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <climits>

using namespace std;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

string bacaTeks()
{
    string teks;
    if (!getline(cin, teks))
    {
        // Input terminal ditutup (Ctrl+D / Ctrl+Z).
        cout << "\n";
        exit(0);
    }
    size_t awal = teks.find_first_not_of(" \t\r");
    if (awal == string::npos)
    {
        return "";
    }
    return teks.substr(awal, teks.find_last_not_of(" \t\r") - awal + 1);
}

void jedaMenu(string pesan = "Tekan Enter untuk kembali...")
{
    cout << "\n" << pesan;
    bacaTeks();
}

string formatRupiah(long long angka)
{
    string s = to_string(angka);
    int awal = angka < 0 ? 1 : 0;
    int pos = (int)s.length() - 3;
    while (pos > awal)
    {
        s.insert(pos, ".");
        pos -= 3;
    }
    return s;
}

string keHurufBesar(string teks)
{
    for (int i = 0; i < (int)teks.length(); i++)
    {
        teks[i] = toupper((unsigned char)teks[i]);
    }
    return teks;
}

bool konfirmasi(string pertanyaan)
{
    while (true)
    {
        cout << pertanyaan << " (y/n): ";
        string jawaban = keHurufBesar(bacaTeks());
        if (jawaban == "Y" || jawaban == "YA")
        {
            return true;
        }
        if (jawaban == "N" || jawaban == "TIDAK")
        {
            return false;
        }
        cout << "[!] Masukkan y atau n.\n";
    }
}

// Periksa seluruh baris dan batas angka sebelum mengalikan dengan 10.
bool bacaBilangan(long long &hasil, long long batas)
{
    string teks = bacaTeks();
    bool negatif = !teks.empty() && teks[0] == '-';
    size_t awal = negatif ? 1 : 0;
    if (awal == teks.size())
    {
        return false;
    }

    long long nilai = 0;
    for (size_t i = awal; i < teks.size(); i++)
    {
        if (teks[i] < '0' || teks[i] > '9')
        {
            return false;
        }
        int digit = teks[i] - '0';
        if (nilai > (batas - digit) / 10)
        {
            return false;
        }
        nilai = nilai * 10 + digit;
    }
    hasil = negatif ? -nilai : nilai;
    return true;
}

bool bacaAngka(int &hasil)
{
    long long nilai;
    if (!bacaBilangan(nilai, INT_MAX))
    {
        return false;
    }
    hasil = (int)nilai;
    return true;
}

string getTanggalSekarang()
{
    time_t sekarang = time(0);
    tm *waktuLokal = localtime(&sekarang);
    if (waktuLokal == nullptr)
    {
        return "-";
    }
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", waktuLokal);
    return string(buf);
}

string getJamSekarang()
{
    time_t sekarang = time(0);
    tm *waktuLokal = localtime(&sekarang);
    if (waktuLokal == nullptr)
    {
        return "-";
    }
    char buf[6];
    strftime(buf, sizeof(buf), "%H:%M", waktuLokal);
    return string(buf);
}
