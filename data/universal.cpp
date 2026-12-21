#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void jedaMenu(string pesan = "Tekan Enter untuk kembali...")
{
    cout << "\n"
         << pesan;
    cin.ignore(1000, '\n');
    cin.get();
}

string formatRupiah(long long angka)
{
    bool negatif = angka < 0;
    long long nilaiAbsolut = negatif ? -angka : angka;
    string s = to_string(nilaiAbsolut);
    int pos = (int)s.length() - 3;
    while (pos > 0)
    {
        s.insert(pos, ".");
        pos -= 3;
    }
    return negatif ? ("-" + s) : s;
}

string keHurufBesar(string teks)
{
    for (int i = 0; i < (int)teks.length(); i++)
    {
        teks[i] = toupper(teks[i]);
    }
    return teks;
}

bool bacaAngka(int &hasil)
{
    if (!(cin >> hasil))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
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
