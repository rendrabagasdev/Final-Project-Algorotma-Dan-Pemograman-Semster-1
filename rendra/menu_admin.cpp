#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <limits>

using namespace std;

// Struktur data untuk item menu dan keranjang pesanan
struct MenuFnB {
    string nama;
    int harga;
};

struct PesananFnB {
    string nama;
    int jumlah;
    int subtotal;
};

// Bersihkan layar terminal (lintas OS: Windows & Linux/macOS)
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Jeda sebelum layar dibersihkan kembali ke menu
void jedaMenu(const string& pesan = "Tekan Enter untuk melanjutkan...") {
    cout << "\n" << pesan;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string formatRupiah(int angka) {
    string s = to_string(angka);
    int pos = static_cast<int>(s.length()) - 3;
    while (pos > 0) {
        s.insert(pos, ".");
        pos -= 3;
    }
    return s;
}

string formatKode(const string& prefix, int nomor) {
    ostringstream oss;
    oss << prefix << "-" << setw(3) << setfill('0') << nomor;
    return oss.str();
}

// Menampilkan daftar menu makanan & minuman
void tampilkanMenuFnB(const vector<MenuFnB>& daftarFnB) {
    cout << "======================================================\n";
    cout << "              MENU MAKANAN & MINUMAN (F&B)            \n";
    cout << "======================================================\n";
    for (size_t i = 0; i < daftarFnB.size(); i++) {
        cout << (i + 1) << ". " << left << setw(25) << daftarFnB[i].nama
             << " - Rp " << formatRupiah(daftarFnB[i].harga) << "\n";
    }
    cout << "------------------------------------------------------\n";
    cout << "0. Kembali / Selesai Pilih F&B\n";
    cout << "------------------------------------------------------\n";
}

// Proses pemilihan item ke dalam keranjang
int prosesPesanFnB(const vector<MenuFnB>& daftarFnB, vector<PesananFnB>& keranjang) {
    int totalFnB = 0;
    char lagi = 'n';

    do {
        clearScreen();
        tampilkanMenuFnB(daftarFnB);

        if (!keranjang.empty()) {
            cout << "Keranjang saat ini: Rp " << formatRupiah(totalFnB) << "\n";
            cout << "------------------------------------------------------\n";
        }

        int pilih;
        cout << "Pilih menu F&B (1-" << daftarFnB.size() << ", atau 0 untuk kembali): ";
        cin >> pilih;

        while (pilih < 0 || pilih > static_cast<int>(daftarFnB.size())) {
            cout << "[!] Pilihan tidak valid. Pilih (0-" << daftarFnB.size() << "): ";
            cin >> pilih;
        }

        if (pilih == 0) {
            break;
        }

        int qty;
        cout << "Jumlah porsi (0 untuk batal item ini): ";
        cin >> qty;
        while (qty < 0) {
            cout << "[!] Jumlah tidak boleh negatif. Masukkan lagi: ";
            cin >> qty;
        }

        if (qty > 0) {
            const MenuFnB& item = daftarFnB[pilih - 1];
            int subtotal = item.harga * qty;
            totalFnB += subtotal;

            // Cek jika item sudah ada di keranjang, gabungkan jumlahnya
            bool sudahAda = false;
            for (size_t i = 0; i < keranjang.size(); i++) {
                if (keranjang[i].nama == item.nama) {
                    keranjang[i].jumlah += qty;
                    keranjang[i].subtotal += subtotal;
                    sudahAda = true;
                    break;
                }
            }
            if (!sudahAda) {
                keranjang.push_back({item.nama, qty, subtotal});
            }
        }

        cout << "Tambah makan/minum lagi? (y/n): ";
        cin >> lagi;
    } while (lagi == 'y' || lagi == 'Y');

    return totalFnB;
}

// Alur transaksi & cetak struk F&B
void fiturBeliFnB(const vector<MenuFnB>& daftarFnB, int& counterFnB) {
    vector<PesananFnB> keranjangFnB;
    int totalBayar = prosesPesanFnB(daftarFnB, keranjangFnB);

    // Jika user langsung tekan 0 tanpa membeli apa pun
    if (keranjangFnB.empty()) {
        return;
    }

    clearScreen();
    cout << "======================================================\n";
    cout << "              PEMBAYARAN MAKAN & MINUM                \n";
    cout << "======================================================\n";
    cout << "TOTAL BAYAR              : Rp " << formatRupiah(totalBayar) << "\n";

    int tunai;
    cout << "Masukkan uang tunai      : Rp ";
    cin >> tunai;
    while (tunai < totalBayar) {
        cout << "[!] Uang kurang! Minimal Rp " << formatRupiah(totalBayar)
             << ". Masukkan lagi: Rp ";
        cin >> tunai;
    }

    int kembalian = tunai - totalBayar;
    string kodeTransaksi = formatKode("FNB", counterFnB++);

    clearScreen();
    cout << "======================================================\n";
    cout << "                  STRUK MAKAN & MINUM                 \n";
    cout << "======================================================\n";
    cout << "Kode Transaksi : " << kodeTransaksi << "\n";
    cout << "Item           :\n";
    for (size_t i = 0; i < keranjangFnB.size(); i++) {
        string label = keranjangFnB[i].nama + " x" + to_string(keranjangFnB[i].jumlah);
        cout << "  - " << left << setw(31) << label
             << "Rp " << right << setw(8) << formatRupiah(keranjangFnB[i].subtotal) << "\n";
    }
    cout << "------------------------------------------------------\n";
    cout << left << setw(15) << "Total Bayar" << ": Rp " << formatRupiah(totalBayar) << "\n";
    cout << left << setw(15) << "Tunai" << ": Rp " << formatRupiah(tunai) << "\n";
    cout << left << setw(15) << "Kembalian" << ": Rp " << formatRupiah(kembalian) << "\n";
    cout << "======================================================\n";
    cout << "        Terima kasih atas pembelian Anda!             \n";
    cout << "======================================================\n";

    jedaMenu("Tekan Enter untuk kembali ke menu F&B...");
}

int main() {
    // Data daftar menu F&B (bisa kamu edit/tambah di sini)
    vector<MenuFnB> daftarFnB = {
        {"Popcorn Small (S)",        25000},
        {"Popcorn Medium (M)",       35000},
        {"Popcorn Large (L)",       45000},
        {"Air Mineral / Soft Drink", 15000}
    };

    int menu = 0;
    int counterFnB = 1;

    do {
        clearScreen();
        cout << "======================================================\n";
        cout << "              KANTIN / F&B BIOSKOP XXI                \n";
        cout << "======================================================\n";
        cout << "1. Lihat Daftar Menu F&B\n";
        cout << "2. Beli Makan & Minum\n";
        cout << "3. Keluar\n";
        cout << "------------------------------------------------------\n";
        cout << "Pilih menu (1-3): ";
        cin >> menu;

        switch (menu) {
            case 1:
                clearScreen();
                tampilkanMenuFnB(daftarFnB);
                jedaMenu("Tekan Enter untuk kembali...");
                break;
            case 2:
                fiturBeliFnB(daftarFnB, counterFnB);
                break;
            case 3:
                clearScreen();
                cout << "Terima kasih telah berkunjung ke Kantin F&B.\n";
                break;
            default:
                cout << "\n[!] Menu tidak valid. Silakan pilih 1-3.\n";
                jedaMenu("Tekan Enter untuk mencoba lagi...");
                break;
        }
    } while (menu != 3);

    return 0;
}