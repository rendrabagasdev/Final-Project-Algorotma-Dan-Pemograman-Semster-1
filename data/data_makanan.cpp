#pragma once
#include <string>
#include <map>

using namespace std;

struct DetailMakanan
{
    string namaMakanan;
    string ukuran;
    long long harga;
};

map<string, DetailMakanan> daftarMakanan = {
    {"M01", {"Popcorn", "Small", 25000}},
    {"M02", {"Popcorn", "Medium", 35000}},
    {"M03", {"Popcorn", "Large", 45000}},
    {"M04", {"Soft Drink", "Small", 15000}},
    {"M05", {"Soft Drink", "Medium", 20000}}};

long long getHargaMakanan(string idMakanan)
{
    auto it = daftarMakanan.find(idMakanan);
    if (it == daftarMakanan.end())
    {
        return 0;
    }
    return it->second.harga;
}

string getLabelMakanan(string idMakanan)
{
    auto it = daftarMakanan.find(idMakanan);
    if (it == daftarMakanan.end())
    {
        return "-";
    }
    return it->second.namaMakanan + " (" + it->second.ukuran + ")";
}

string getIdMakananByIndex(int nomor)
{
    if (nomor < 1 || nomor > (int)daftarMakanan.size())
    {
        return "";
    }
    int idx = 1;
    for (const auto &entry : daftarMakanan)
    {
        if (idx == nomor)
        {
            return entry.first;
        }
        idx++;
    }
    return "";
}
