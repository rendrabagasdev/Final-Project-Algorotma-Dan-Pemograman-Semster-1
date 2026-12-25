#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "../data/universal.cpp"
#include "../data/data_film.cpp"
#include "../data/data_transaksi.cpp"

using namespace std;

int counterFilm = 5;

string buatIdFilm()
{
    counterFilm++;
    if (counterFilm < 10)
    {
        return "F0" + to_string(counterFilm);
    }
    return "F" + to_string(counterFilm);
}

bool loginAdmin()
{
    int percobaan = 3;
    string user, pass;

    while (percobaan > 0)
    {
        clearScreen();
        cout << "==============================================================\n";
        cout << "                         LOGIN ADMIN                          \n";
        cout << "==============================================================\n";
        cout << "Username : ";
        user = bacaTeks();
        cout << "Password : ";
        pass = bacaTeks();

        if (user == "admin" && pass == "admin123")
        {
            return true;
        }

        percobaan--;
        cout << "[!] Username atau password salah. Sisa percobaan: " << percobaan << "\n";
        if (percobaan > 0)
        {
            jedaMenu("Tekan Enter untuk coba lagi...");
        }
    }

    cout << "[!] Akses admin ditolak.\n";
    jedaMenu();
    return false;
}

void tampilkanTabelFilmAdmin()
{
    cout << "====================================================================================\n";
    cout << "                            DAFTAR FILM & JADWAL TAYANG                             \n";
    cout << "====================================================================================\n";
    cout << left << setw(5) << "ID" << "| "
         << setw(18) << "Judul" << "| "
         << setw(19) << "Genre" << "| "
         << setw(7) << "Durasi" << "| "
         << setw(18) << "Studio" << "| "
         << setw(6) << "Jam" << "| Harga\n";
    cout << "------------------------------------------------------------------------------------\n";

    if (daftarFilm.empty())
    {
        cout << "[i] Belum ada data film.\n";
        return;
    }

    for (const auto &entry : daftarFilm)
    {
        cout << left << setw(5) << entry.first << "| "
             << setw(18) << entry.second.judul << "| "
             << setw(19) << entry.second.genre << "| "
             << setw(7) << (to_string(entry.second.durasiMenit) + "m") << "| "
             << setw(18) << getLabelStudioFilm(entry.first) << "| "
             << setw(6) << entry.second.jamTayang << "| Rp "
             << formatRupiah(getHargaFilm(entry.first)) << "\n";
    }
    cout << "------------------------------------------------------------------------------------\n";
}

void tampilkanTabelStudioAdmin()
{
    cout << "==============================================================\n";
    cout << "                   DAFTAR STUDIO & HARGA TIKET                \n";
    cout << "==============================================================\n";
    cout << left << setw(5) << "ID" << "| "
         << setw(12) << "Studio" << "| "
         << setw(12) << "Tipe" << "| Harga Tiket\n";
    cout << "--------------------------------------------------------------\n";

    for (const auto &entry : daftarStudio)
    {
        cout << left << setw(5) << entry.first << "| "
             << setw(12) << entry.second.namaStudio << "| "
             << setw(12) << entry.second.tipe << "| Rp "
             << formatRupiah(entry.second.hargaTiket) << "\n";
    }
    cout << "--------------------------------------------------------------\n";
}

string bacaTeksWajib(string label)
{
    cout << label;
    string teks = bacaTeks();
    while (teks.empty())
    {
        cout << "[!] Tidak boleh kosong. " << label;
        teks = bacaTeks();
    }
    return teks;
}

int bacaDurasi()
{
    int durasi;
    cout << "Durasi (menit): ";
    while (!bacaAngka(durasi) || durasi < 1 || durasi > 1440)
    {
        cout << "[!] Masukkan durasi 1-1440 menit: ";
    }
    return durasi;
}

string pilihStudio()
{
    tampilkanTabelStudioAdmin();
    while (true)
    {
        cout << "Pilih ID Studio (contoh S01): ";
        string id = keHurufBesar(bacaTeks());
        if (daftarStudio.find(id) != daftarStudio.end())
        {
            return id;
        }
        cout << "[!] ID studio tidak ditemukan.\n";
    }
}

int jamKeMenit(string teks)
{
    if (teks.size() != 5 || teks[2] != ':')
    {
        return -1;
    }
    for (int i = 0; i < 5; i++)
    {
        if (i != 2 && (teks[i] < '0' || teks[i] > '9'))
        {
            return -1;
        }
    }
    int jam = stoi(teks.substr(0, 2));
    int menit = stoi(teks.substr(3, 2));
    if (jam > 23 || menit > 59)
    {
        return -1;
    }
    return jam * 60 + menit;
}

string bacaJamTayang()
{
    cout << "Jam tayang (contoh 16:30): ";
    string jam = bacaTeks();
    while (jamKeMenit(jam) < 0)
    {
        cout << "[!] Jam tidak valid. Masukkan 00:00 sampai 23:59: ";
        jam = bacaTeks();
    }
    return jam;
}

string cariBentrok(const DetailFilm &film, string idEdit)
{
    int mulai = jamKeMenit(film.jamTayang);
    int selesai = mulai + film.durasiMenit;
    for (const auto &item : daftarFilm)
    {
        const DetailFilm &lain = item.second;
        if (item.first == idEdit || lain.idStudio != film.idStudio)
        {
            continue;
        }
        // Jadwal harian bisa melewati tengah malam.
        int jamLain = jamKeMenit(lain.jamTayang);
        for (int hari = -1; hari <= 1; hari++)
        {
            int mulaiLain = jamLain + hari * 1440;
            int selesaiLain = mulaiLain + lain.durasiMenit;
            if (mulai < selesaiLain && mulaiLain < selesai)
            {
                return item.first;
            }
        }
    }
    return "";
}

string simpanFilm(const DetailFilm &film, string idEdit)
{
    string bentrok = cariBentrok(film, idEdit);
    if (!bentrok.empty())
    {
        return "[!] Jadwal bentrok dengan " + bentrok + " di " + film.idStudio + ". Perubahan dibatalkan.";
    }
    if (idEdit.empty())
    {
        string idBaru = buatIdFilm();
        daftarFilm[idBaru] = film;
        return "[i] Film " + idBaru + " (" + film.judul + ") berhasil ditambahkan.";
    }
    daftarFilm.at(idEdit) = film;
    return "[i] Data film " + idEdit + " berhasil diperbarui.";
}

string tambahFilm()
{
    DetailFilm film;
    film.judul = bacaTeksWajib("Judul Film    : ");
    film.genre = bacaTeksWajib("Genre         : ");
    film.durasiMenit = bacaDurasi();
    film.idStudio = pilihStudio();
    film.jamTayang = bacaJamTayang();
    return simpanFilm(film, "");
}

string editFilm(string idFilm)
{
    // Ubah salinan dahulu agar jadwal lama tetap utuh jika terjadi bentrok.
    DetailFilm film = daftarFilm.at(idFilm);
    cout << "1. Judul  2. Genre  3. Durasi  4. Studio  5. Jam Tayang  0. Batal\n";
    cout << "Pilih (0-5): ";
    int bagian;
    if (!bacaAngka(bagian))
    {
        return "[!] Pilihan ubah tidak valid.";
    }
    switch (bagian)
    {
    case 0:
        return "";
    case 1:
        film.judul = bacaTeksWajib("Judul baru: ");
        break;
    case 2:
        film.genre = bacaTeksWajib("Genre baru: ");
        break;
    case 3:
        film.durasiMenit = bacaDurasi();
        break;
    case 4:
        film.idStudio = pilihStudio();
        break;
    case 5:
        film.jamTayang = bacaJamTayang();
        break;
    default:
        return "[!] Pilihan ubah tidak valid.";
    }
    return simpanFilm(film, idFilm);
}

string hapusFilm(string idFilm)
{
    if (idFilm == pesananAktif.idFilm)
    {
        return "[!] Film masih ada di keranjang pengunjung.";
    }
    if (!konfirmasi("Yakin hapus film [" + idFilm + "] " + daftarFilm.at(idFilm).judul + "?"))
    {
        return "[i] Penghapusan dibatalkan.";
    }
    daftarFilm.erase(idFilm);
    return "[i] Film " + idFilm + " berhasil dihapus.";
}

void kelolaFilm()
{
    string status;
    while (true)
    {
        clearScreen();
        tampilkanTabelFilmAdmin();
        cout << status << "\n";
        cout << "1. Tambah Film Baru\n";
        cout << "2. Edit Film / Jadwal\n";
        cout << "3. Hapus Film\n";
        cout << "0. Kembali ke Menu Admin\n";
        cout << "Pilih (0-3): ";
        int pilih;
        if (!bacaAngka(pilih) || pilih < 0 || pilih > 3)
        {
            status = "[!] Pilihan tidak valid. Pilih 0 - 3.";
            continue;
        }
        if (pilih == 0)
        {
            return;
        }
        if (pilih == 1)
        {
            status = tambahFilm();
            continue;
        }
        if (daftarFilm.empty())
        {
            status = "[!] Belum ada film.";
            continue;
        }
        cout << "Masukkan ID film (contoh F01): ";
        string id = keHurufBesar(bacaTeks());
        if (daftarFilm.find(id) == daftarFilm.end())
        {
            status = "[!] ID film " + id + " tidak ditemukan.";
            continue;
        }
        if (pilih == 2)
        {
            status = editFilm(id);
        }
        else
        {
            status = hapusFilm(id);
        }
    }
}

void ubahHargaTiket()
{
    string status;
    while (true)
    {
        clearScreen();
        tampilkanTabelStudioAdmin();
        cout << status << "\n";
        cout << "Masukkan ID Studio yang ingin diubah harganya (atau 0 kembali): ";
        string id = keHurufBesar(bacaTeks());
        if (id == "0")
        {
            return;
        }
        if (daftarStudio.find(id) == daftarStudio.end())
        {
            status = "[!] ID studio " + id + " tidak ditemukan.";
            continue;
        }

        DetailStudio &studio = daftarStudio.at(id);
        cout << "Harga baru untuk " << studio.namaStudio << " (" << studio.tipe << "): Rp ";
        long long harga;
        while (!bacaBilangan(harga, INT_MAX) || harga <= 0)
        {
            cout << "[!] Masukkan harga 1-" << INT_MAX << ": Rp ";
        }
        studio.hargaTiket = harga;
        status = "[i] Harga tiket " + id + " berhasil diubah menjadi Rp " + formatRupiah(harga) + ".";
    }
}

void prosesRekapPenjualan()
{
    clearScreen();
    cout << "=============================================================================\n";
    cout << "                     REKAP PENJUALAN TRANSAKSI (LUNAS)                       \n";
    cout << "=============================================================================\n";

    if (riwayatTransaksi.empty())
    {
        cout << "[i] Belum ada data transaksi yang tercatat.\n";
        return;
    }

    int totalTiketTerjual = 0;
    int totalFnBTerjual = 0;

    cout << left << setw(5) << "ID" << "| "
         << setw(11) << "Tanggal" << "| "
         << setw(6) << "Jam" << "| "
         << setw(5) << "Film" << "| "
         << setw(10) << "Kursi" << "| "
         << setw(5) << "Tiket" << "| "
         << setw(8) << "F&B" << "| "
         << setw(4) << "Jml" << "| Total\n";
    cout << "-----------------------------------------------------------------------------\n";

    for (const auto &trx : riwayatTransaksi)
    {
        const Pesanan &p = trx.detailPesanan;

        string daftarKursi = "";
        for (int i = 0; i < (int)p.tempatDuduk.size(); i++)
        {
            daftarKursi += p.tempatDuduk[i];
            if (i < (int)p.tempatDuduk.size() - 1)
            {
                daftarKursi += ",";
            }
        }
        if (daftarKursi.empty())
        {
            daftarKursi = "-";
        }

        string daftarFnBStr = "";
        for (int i = 0; i < (int)p.daftarFnB.size(); i++)
        {
            daftarFnBStr += p.daftarFnB[i].idMakanan;
            if (i < (int)p.daftarFnB.size() - 1)
            {
                daftarFnBStr += ",";
            }
        }
        if (daftarFnBStr.empty())
        {
            daftarFnBStr = "-";
        }

        int jmlTiket = (int)p.tempatDuduk.size();
        int jmlMakanan = hitungJumlahFnB(p);

        cout << left << setw(5) << trx.idTransaksi << "| "
             << setw(11) << trx.tanggal << "| "
             << setw(6) << trx.jam << "| "
             << setw(5) << (p.idFilm.empty() ? "-" : p.idFilm) << "| "
             << setw(10) << daftarKursi << "| "
             << setw(5) << jmlTiket << "| "
             << setw(8) << daftarFnBStr << "| "
             << setw(4) << jmlMakanan << "| Rp "
             << formatRupiah(trx.totalBayar) << "\n";

        totalTiketTerjual += jmlTiket;
        totalFnBTerjual += jmlMakanan;
    }

    cout << "-----------------------------------------------------------------------------\n";
    cout << left << setw(21) << "Total Transaksi" << ": " << riwayatTransaksi.size() << " transaksi\n";
    cout << left << setw(21) << "Total Tiket Terjual" << ": " << totalTiketTerjual << " tiket\n";
    cout << left << setw(21) << "Total Item F&B" << ": " << totalFnBTerjual << " item\n";
}

void prosesTotalPendapatan()
{
    clearScreen();
    cout << "==============================================================\n";
    cout << "                   LAPORAN TOTAL PENDAPATAN                   \n";
    cout << "==============================================================\n";

    if (riwayatTransaksi.empty())
    {
        cout << "[i] Belum ada data transaksi yang tercatat.\n";
        return;
    }

    long long pendapatanTiket = 0;
    long long pendapatanMakanan = 0;

    for (const auto &trx : riwayatTransaksi)
    {
        pendapatanTiket += trx.totalTiket;
        pendapatanMakanan += trx.totalFnB;
    }

    long long grandTotal = pendapatanTiket + pendapatanMakanan;

    cout << left << setw(32) << "Kategori Pendapatan" << "| Nominal\n";
    cout << "--------------------------------------------------------------\n";

    cout << left << setw(32) << "Pendapatan Tiket Bioskop"
         << "| Rp " << right << setw(15) << formatRupiah(pendapatanTiket) << "\n";

    cout << left << setw(32) << "Pendapatan Makanan & Minuman"
         << "| Rp " << right << setw(15) << formatRupiah(pendapatanMakanan) << "\n";

    cout << "--------------------------------------------------------------\n";
    cout << left << setw(32) << "TOTAL KESELURUHAN"
         << "| Rp " << right << setw(15) << formatRupiah(grandTotal) << "\n";
    cout << "==============================================================\n";
}

void tampilkanMenuAdmin()
{
    cout << "==============================================================\n";
    cout << "                       PANEL MENU ADMIN                       \n";
    cout << "==============================================================\n";
    cout << "1. Kelola Data Film & Jadwal\n";
    cout << "2. Ubah Harga Tiket Studio\n";
    cout << "3. Rekap Penjualan (Riwayat Transaksi)\n";
    cout << "4. Total Pendapatan\n";
    cout << "5. Kembali Ke Menu Utama\n";
    cout << "--------------------------------------------------------------\n";
}

void menuAdmin()
{
    if (!loginAdmin())
    {
        return;
    }

    string pesanError;
    while (true)
    {
        clearScreen();
        tampilkanMenuAdmin();
        cout << pesanError << "\n";
        pesanError = "";
        cout << "Masukkan pilihan (1-5): ";
        int pilihan;
        if (!bacaAngka(pilihan) || pilihan < 1 || pilihan > 5)
        {
            pesanError = "[!] Input tidak valid. Pilih angka 1 - 5.";
            continue;
        }
        switch (pilihan)
        {
        case 1:
            kelolaFilm();
            continue;
        case 2:
            ubahHargaTiket();
            continue;
        case 3:
            prosesRekapPenjualan();
            break;
        case 4:
            prosesTotalPendapatan();
            break;
        case 5:
            return;
        }
        if (!konfirmasi("Kembali ke menu admin?"))
        {
            return;
        }
    }
}
