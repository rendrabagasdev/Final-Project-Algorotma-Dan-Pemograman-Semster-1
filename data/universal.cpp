#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string CYAN = "\033[36m";
const string YELLOW = "\033[33m";
const string GREEN = "\033[32m";
const string RED = "\033[31m";

inline void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

inline void jedaMenu(const string &pesan = "Tekan Enter untuk kembali...")
{
    cout << "\n"
         << pesan;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

inline string intKeString(long long angka)
{
    ostringstream oss;
    oss << angka;
    return oss.str();
}

inline string formatRupiah(long long angka)
{
    bool negatif = angka < 0;
    long long nilaiAbsolut = negatif ? -angka : angka;
    string s = intKeString(nilaiAbsolut);
    int pos = static_cast<int>(s.length()) - 3;
    while (pos > 0)
    {
        s.insert(pos, ".");
        pos -= 3;
    }
    return negatif ? ("-" + s) : s;
}

inline string keHurufBesar(string teks)
{
    for (size_t i = 0; i < teks.length(); i++)
    {
        teks[i] = static_cast<char>(toupper(static_cast<unsigned char>(teks[i])));
    }
    return teks;
}

inline bool bacaAngka(int &hasil)
{
    if (!(cin >> hasil))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

inline string getTanggalSekarang()
{
    time_t sekarang = time(nullptr);
    tm *waktuLokal = localtime(&sekarang);
    if (waktuLokal == nullptr)
    {
        return "-";
    }
    ostringstream oss;
    oss << setfill('0') << setw(4) << (waktuLokal->tm_year + 1900) << "-"
        << setw(2) << (waktuLokal->tm_mon + 1) << "-"
        << setw(2) << waktuLokal->tm_mday;
    return oss.str();
}

inline string getJamSekarang()
{
    time_t sekarang = time(nullptr);
    tm *waktuLokal = localtime(&sekarang);
    if (waktuLokal == nullptr)
    {
        return "-";
    }
    ostringstream oss;
    oss << setfill('0') << setw(2) << waktuLokal->tm_hour << ":"
        << setw(2) << waktuLokal->tm_min;
    return oss.str();
}
