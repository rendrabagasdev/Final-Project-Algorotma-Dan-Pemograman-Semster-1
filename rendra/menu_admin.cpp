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
        cin >> user;
        cout << "Password : ";
        cin >> pass;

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

void kelolaFilm()
{
    int pilih = 0;
    string pesanStatus = "";

    while (true)
    {
        clearScreen();
        tampilkanTabelFilmAdmin();

        if (!pesanStatus.empty())
        {
            cout << pesanStatus << "\n";
            cout << "------------------------------------------------------------------------------------\n";
            pesanStatus = "";
        }

        cout << "1. Tambah Film Baru\n";
        cout << "2. Edit Film / Jadwal\n";
        cout << "3. Hapus Film\n";
        cout << "0. Kembali ke Menu Admin\n";
        cout << "------------------------------------------------------------------------------------\n";
        cout << "Pilih (0-3): ";

        if (!bacaAngka(pilih))
        {
            pesanStatus = "[!] Pilihan harus berupa angka.";
            continue;
        }

        if (pilih == 0)
        {
            break;
        }
        else if (pilih == 1)
        {
            DetailFilm filmBaru;
            cin.ignore(1000, '\n');

            cout << "Judul Film    : ";
            getline(cin, filmBaru.judul);
            cout << "Genre         : ";
            getline(cin, filmBaru.genre);

            cout << "Durasi (menit): ";
            while (!bacaAngka(filmBaru.durasiMenit) || filmBaru.durasiMenit <= 0)
            {
                cout << "[!] Durasi tidak valid. Masukkan angka > 0: ";
            }

            cout << "\n";
            tampilkanTabelStudioAdmin();
            while (true)
            {
                cout << "Pilih ID Studio (contoh S01): ";
                cin >> filmBaru.idStudio;
                filmBaru.idStudio = keHurufBesar(filmBaru.idStudio);
                if (daftarStudio.find(filmBaru.idStudio) != daftarStudio.end())
                {
                    break;
                }
                cout << "[!] ID studio tidak ditemukan.\n";
            }

            cout << "Jam Tayang (contoh 16:30): ";
            cin >> filmBaru.jamTayang;

            string idBaru = buatIdFilm();
            daftarFilm[idBaru] = filmBaru;
            pesanStatus = "[i] Film " + idBaru + " (" + filmBaru.judul + ") berhasil ditambahkan.";
        }
        else if (pilih == 2)
        {
            if (daftarFilm.empty())
            {
                pesanStatus = "[!] Tidak ada film yang bisa diedit.";
                continue;
            }

            string idEdit;
            cout << "Masukkan ID Film yang ingin diedit (contoh F01): ";
            cin >> idEdit;
            idEdit = keHurufBesar(idEdit);

            if (daftarFilm.find(idEdit) == daftarFilm.end())
            {
                pesanStatus = "[!] ID film " + idEdit + " tidak ditemukan.";
                continue;
            }

            cout << "Bagian yang diubah:\n";
            cout << "1. Judul  2. Genre  3. Durasi  4. Studio  5. Jam Tayang  0. Batal\n";
            cout << "Pilih (0-5): ";
            int subPilih = 0;
            if (!bacaAngka(subPilih) || subPilih < 0 || subPilih > 5)
            {
                pesanStatus = "[!] Pilihan ubah tidak valid.";
                continue;
            }

            if (subPilih == 0)
            {
                continue;
            }
            else if (subPilih == 1)
            {
                cin.ignore(1000, '\n');
                cout << "Judul baru: ";
                getline(cin, daftarFilm[idEdit].judul);
            }
            else if (subPilih == 2)
            {
                cin.ignore(1000, '\n');
                cout << "Genre baru: ";
                getline(cin, daftarFilm[idEdit].genre);
            }
            else if (subPilih == 3)
            {
                int durasiBaru = 0;
                cout << "Durasi baru (menit): ";
                while (!bacaAngka(durasiBaru) || durasiBaru <= 0)
                {
                    cout << "[!] Durasi harus > 0: ";
                }
                daftarFilm[idEdit].durasiMenit = durasiBaru;
            }
            else if (subPilih == 4)
            {
                tampilkanTabelStudioAdmin();
                string studioBaru;
                while (true)
                {
                    cout << "ID Studio baru: ";
                    cin >> studioBaru;
                    studioBaru = keHurufBesar(studioBaru);
                    if (daftarStudio.find(studioBaru) != daftarStudio.end())
                    {
                        daftarFilm[idEdit].idStudio = studioBaru;
                        break;
                    }
                    cout << "[!] ID studio tidak ditemukan.\n";
                }
            }
            else if (subPilih == 5)
            {
                cout << "Jam tayang baru (contoh 18:45): ";
                cin >> daftarFilm[idEdit].jamTayang;
            }

            pesanStatus = "[i] Data film " + idEdit + " berhasil diperbarui.";
        }
        else if (pilih == 3)
        {
            if (daftarFilm.empty())
            {
                pesanStatus = "[!] Tidak ada film yang bisa dihapus.";
                continue;
            }

            string idHapus;
            cout << "Masukkan ID Film yang ingin dihapus (contoh F01): ";
            cin >> idHapus;
            idHapus = keHurufBesar(idHapus);

            if (daftarFilm.find(idHapus) == daftarFilm.end())
            {
                pesanStatus = "[!] ID film " + idHapus + " tidak ditemukan.";
                continue;
            }

            char yakin = 'n';
            cout << "Yakin hapus film [" << idHapus << "] " << daftarFilm[idHapus].judul << "? (y/n): ";
            cin >> yakin;
            if (yakin == 'y' || yakin == 'Y')
            {
                daftarFilm.erase(idHapus);
                pesanStatus = "[i] Film " + idHapus + " berhasil dihapus.";
            }
            else
            {
                pesanStatus = "[i] Penghapusan dibatalkan.";
            }
        }
        else
        {
            pesanStatus = "[!] Pilihan tidak valid. Pilih 0 - 3.";
        }
    }
}

void ubahHargaTiket()
{
    string idStudio;
    string pesanStatus = "";

    while (true)
    {
        clearScreen();
        tampilkanTabelStudioAdmin();

        if (!pesanStatus.empty())
        {
            cout << pesanStatus << "\n";
            cout << "--------------------------------------------------------------\n";
            pesanStatus = "";
        }

        cout << "Masukkan ID Studio yang ingin diubah harganya (atau 0 kembali): ";
        cin >> idStudio;
        idStudio = keHurufBesar(idStudio);

        if (idStudio == "0")
        {
            break;
        }

        if (daftarStudio.find(idStudio) == daftarStudio.end())
        {
            pesanStatus = "[!] ID studio " + idStudio + " tidak ditemukan.";
            continue;
        }

        int hargaBaru = 0;
        cout << "Harga baru untuk " << daftarStudio[idStudio].namaStudio
             << " (" << daftarStudio[idStudio].tipe << "): Rp ";
        while (!bacaAngka(hargaBaru) || hargaBaru <= 0)
        {
            cout << "[!] Harga harus angka > 0. Masukkan lagi: Rp ";
        }

        daftarStudio[idStudio].hargaTiket = hargaBaru;
        pesanStatus = "[i] Harga tiket " + idStudio + " berhasil diubah menjadi Rp " + formatRupiah(hargaBaru) + ".";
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
        Pesanan p = trx.detailPesanan;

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

    int pilihan;
    string kembali;
    string pesanError = "";

    while (true)
    {
        clearScreen();
        tampilkanMenuAdmin();

        if (!pesanError.empty())
        {
            cout << "[!] " << pesanError << "\n";
            cout << "--------------------------------------------------------------\n";
            pesanError = "";
        }

        cout << "Masukkan pilihan (1-5): ";
        if (!bacaAngka(pilihan))
        {
            pesanError = "Input Tidak Valid! Harap masukkan angka.";
            continue;
        }

        if (pilihan == 1)
        {
            kelolaFilm();
            continue;
        }
        else if (pilihan == 2)
        {
            ubahHargaTiket();
            continue;
        }
        else if (pilihan == 3)
        {
            prosesRekapPenjualan();
        }
        else if (pilihan == 4)
        {
            prosesTotalPendapatan();
        }
        else if (pilihan == 5)
        {
            break;
        }
        else
        {
            pesanError = "Input Tidak Valid! Pilih angka 1 - 5.";
            continue;
        }

        cout << "\n--------------------------------------------------------------\n";
        while (true)
        {
            cout << "Kembali Ke Menu Admin? (Ya/Tidak): ";
            cin >> kembali;
            kembali = keHurufBesar(kembali);

            if (kembali == "YA")
            {
                break;
            }
            else if (kembali == "TIDAK")
            {
                return;
            }
            else
            {
                cout << "[!] Ketik 'Ya' atau 'Tidak'.\n";
            }
        }
    }
}
