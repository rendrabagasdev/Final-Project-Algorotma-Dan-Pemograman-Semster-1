#pragma once
#include <string>
#include <map>

using namespace std;

struct DetailStudio
{
    string namaStudio;
    string tipe;
    int hargaTiket;
};

map<string, DetailStudio> daftarStudio = {
    {"S01", {"Studio 1", "IMAX", 65000}},
    {"S02", {"Studio 2", "Reguler", 40000}},
    {"S03", {"Studio 3", "Reguler", 40000}},
    {"S04", {"Studio 4", "Premiere", 85000}}};

struct DetailFilm
{
    string judul;
    string genre;
    int durasiMenit;
    string idStudio; // Foreign key ke daftarStudio
    string jamTayang;
};

map<string, DetailFilm> daftarFilm = {
    {"F01", {"Dune: Part Two", "Sci-Fi / Action", 166, "S01", "13:00"}},
    {"F02", {"Agak Laen", "Komedi / Horor", 119, "S02", "15:15"}},
    {"F03", {"Kung Fu Panda 4", "Animasi / Keluarga", 94, "S03", "14:00"}},
    {"F04", {"Exhuma", "Horor / Misteri", 134, "S04", "19:30"}},
    {"F05", {"Godzilla x Kong", "Action / Fantasy", 115, "S01", "20:00"}}};

inline int getHargaFilm(const string &idFilm)
{
    auto itFilm = daftarFilm.find(idFilm);
    if (itFilm == daftarFilm.end())
    {
        return 0;
    }
    auto itStudio = daftarStudio.find(itFilm->second.idStudio);
    if (itStudio == daftarStudio.end())
    {
        return 0;
    }
    return itStudio->second.hargaTiket;
}

inline string getLabelStudioFilm(const string &idFilm)
{
    auto itFilm = daftarFilm.find(idFilm);
    if (itFilm == daftarFilm.end())
    {
        return "-";
    }
    auto itStudio = daftarStudio.find(itFilm->second.idStudio);
    if (itStudio == daftarStudio.end())
    {
        return "-";
    }
    return itStudio->second.namaStudio + " (" + itStudio->second.tipe + ")";
}
