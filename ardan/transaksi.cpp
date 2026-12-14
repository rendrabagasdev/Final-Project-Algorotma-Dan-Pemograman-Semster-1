#include <iostream>
#include <string>
#include "../data/data_film.cpp"
#include <cstdlib>
using namespace std;

int main() {
    //pembelian tiket bioskop
    int jumlah_tiket;
    cout << "+========================================+" << endl;
    cout << "         Pembelian Tiket Bioskop        " << endl;
    cout << "+========================================+" << endl;
    cout << "               DAFTAR FILM                " << endl;
    cout << "+========================================+" << endl;
    cout <<"1. "<<daftarFilm["F01"].judul <<"\t - Rp 20.000"<< endl;
    cout <<"2. "<<daftarFilm["F02"].judul <<"\t\t - Rp 20.000"<< endl;
    cout <<"3. "<<daftarFilm["F03"].judul <<"\t - Rp 20.000"<< endl;
    cout <<"4. "<<daftarFilm["F04"].judul <<"\t\t - Rp 20.000"<< endl;
    cout <<"5. "<<daftarFilm["F05"].judul <<"\t - Rp 20.000"<< endl;
    cout << "+========================================+" << endl;
    cout <<"pilih film = ";
    string film;
    cin >> film;

    //MASUKKAN JUMLAH TIKET
    cout << "masukkan jumlah tiket = ";
    cin >> jumlah_tiket;

    system("cls");

    //TAMPILKAN PILIHAN KURSI
    cout << "+========================================+" << endl;
    cout << "             PILIHAN KURSI              " << endl;
    cout << "+========================================+" << endl;
   
}