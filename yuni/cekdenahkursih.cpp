#pragma once

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// --- MOCK DATA (hapus saat digabung ke proyek tim) ---
struct Film {
    string id;
    string judul;
    string studio;
    vector<string> jadwal;
};

struct Transaksi {
    string idFilm;
    string jadwal;
    vector<string> kursi;
};

bool isKursiTerisi(const Transaksi& t, const string& kodeKursi) {
    for (int i = 0; i < (int)t.kursi.size(); i++) {
        if (t.kursi[i] == kodeKursi) {
            return true;
        }
    }
    return false;
}

string angkaKeString(int n) {
    if (n == 0) return "0";
    string hasil = "";
    int temp = n;
    while (temp > 0) {
        char digit = '0' + (temp % 10);
        hasil = digit + hasil;
        temp = temp / 10;
    }
    return hasil;
}
// --- AKHIR MOCK DATA ---

void bersihkanLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void tampilkanDenahKursi(
    const Film& film,
    const string& jadwal,
    const vector<Transaksi>& riwayatTransaksi
) {
    int jumlahBaris = 5; // A - E
    int jumlahKolom = 8; // 1 - 8

    cout << "\n======================================================\n";
    cout << " Film   : " << film.judul << " (" << film.id << ")\n";
    cout << " Studio : " << film.studio << " | Jadwal: " << jadwal << "\n";
    cout << "======================================================\n";
    cout << "                      [ LAYAR ]\n\n";

    cout << "      ";
    for (int c = 1; c <= jumlahKolom; c++) {
        cout << " " << c << "  ";
    }
    cout << "\n";

    string hurufBaris = "ABCDE";
    int tersedia = 0;
    int terisi = 0;

    for (int r = 0; r < jumlahBaris; r++) {
        char baris = hurufBaris[r];
        cout << "  " << baris << "   ";

        for (int c = 1; c <= jumlahKolom; c++) {
            string kodeKursi = string(1, baris) + angkaKeString(c);

            bool terisiLunas = false;
            for (int i = 0; i < (int)riwayatTransaksi.size(); i++) {
                const Transaksi& t = riwayatTransaksi[i];
                if (t.idFilm == film.id && t.jadwal == jadwal) {
                    if (isKursiTerisi(t, kodeKursi)) {
                        terisiLunas = true;
                        break;
                    }
                }
            }

            if (terisiLunas) {
                cout << "[X] ";
                terisi++;
            } else {
                cout << "[O] ";
                tersedia++;
            }
        }
        cout << "\n";
    }

    cout << "\n Keterangan : [O] Tersedia   |   [X] Terisi\n";
    cout << " Ringkasan  : " << tersedia << " Tersedia, " << terisi << " Terisi\n";
    cout << "======================================================\n";
}

int main() {
    vector<Film> daftarFilm;

    Film f1;
    f1.id = "F01";
    f1.judul = "Dune: Part Two";
    f1.studio = "Studio 1 (IMAX)";
    f1.jadwal.push_back("13:00");
    f1.jadwal.push_back("16:30");
    daftarFilm.push_back(f1);

    Film f2;
    f2.id = "F02";
    f2.judul = "Agak Laen";
    f2.studio = "Studio 2 (Reguler)";
    f2.jadwal.push_back("14:00");
    f2.jadwal.push_back("19:15");
    daftarFilm.push_back(f2);

    vector<Transaksi> riwayatTransaksi;

    Transaksi t1;
    t1.idFilm = "F01";
    t1.jadwal = "13:00";
    t1.kursi.push_back("A1");
    t1.kursi.push_back("A2");
    riwayatTransaksi.push_back(t1);

    Transaksi t2;
    t2.idFilm = "F02";
    t2.jadwal = "14:00";
    t2.kursi.push_back("A3");
    riwayatTransaksi.push_back(t2);

    bersihkanLayar();

    while (true) {
        cout << "\n=== CEK DENAH KURSI (PILIH FILM) ===\n";
        for (int i = 0; i < (int)daftarFilm.size(); i++) {
            cout << (i + 1) << ". " << daftarFilm[i].judul
                 << " (" << daftarFilm[i].id << " - " << daftarFilm[i].studio << ")\n";
        }
        cout << "0. Keluar\n";
        cout << "Pilih film: ";

        int pilihFilm;
        if (!(cin >> pilihFilm)) {
            cin.clear();
            cin.ignore(1000, '\n');
            bersihkanLayar();
            cout << "Input tidak valid. Masukkan angka.\n";
            continue;
        }

        bersihkanLayar(); // Hapus output menu film setelah memilih

        if (pilihFilm == 0) {
            cout << "Selesai mengecek denah.\n";
            break;
        }

        if (pilihFilm < 1 || pilihFilm > (int)daftarFilm.size()) {
            cout << "Pilihan film di luar daftar.\n";
            continue;
        }

        Film filmTerpilih = daftarFilm[pilihFilm - 1];

        cout << "\n=== PILIH JADWAL (" << filmTerpilih.judul << ") ===\n";
        for (int j = 0; j < (int)filmTerpilih.jadwal.size(); j++) {
            cout << (j + 1) << ". " << filmTerpilih.jadwal[j] << "\n";
        }
        cout << "Pilih jadwal: ";

        int pilihJadwal;
        if (!(cin >> pilihJadwal) || pilihJadwal < 1 || pilihJadwal > (int)filmTerpilih.jadwal.size()) {
            cin.clear();
            cin.ignore(1000, '\n');
            bersihkanLayar();
            cout << "Pilihan jadwal tidak valid.\n";
            continue;
        }

        bersihkanLayar(); // Hapus output menu jadwal setelah memilih

        string jadwalTerpilih = filmTerpilih.jadwal[pilihJadwal - 1];
        tampilkanDenahKursi(filmTerpilih, jadwalTerpilih, riwayatTransaksi);

        cout << "\nKetik 0 lalu Enter untuk kembali ke menu film (atau angka lain untuk lanjut): ";
        int kembali;
        if (!(cin >> kembali)) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        bersihkanLayar(); // Hapus denah sebelum tampilkan menu film lagi
    }

    return 0;
}