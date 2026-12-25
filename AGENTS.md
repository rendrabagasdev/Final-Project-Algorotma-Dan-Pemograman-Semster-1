# AGENTS.md

Panduan kerja dan arsitektur untuk **Final Project Algoritma dan Pemrograman Semester 1 (Universitas Amikom)** — Aplikasi CLI **Sistem Pemesanan & Kasir Bioskop** berbasis C++.

---

## 1. Gambaran Project
- Bahasa: **C++** (kompilasi standar `g++`, semua data disimpan *in-memory* menggunakan `struct`, `std::map`, dan `std::vector`, tanpa database atau file eksternal).
- Antarmuka: **CLI / Terminal** dengan dua peran utama: Pengunjung (lihat film, cek denah kursi, beli tiket, beli F&B, pembayaran & cetak struk) dan Admin (kelola film/jadwal, ubah harga tiket studio, rekap penjualan, total pendapatan).

---

## 2. Aturan Kode (Wajib Diikuti)
1. **Hanya gunakan file `.cpp`, jangan buat file `.h`.**
   - Setiap file `.cpp` selain `main.cpp` wajib diawali `#pragma once` dan di-include langsung menggunakan `#include "...cpp"`.
2. **Kode harus sederhana dan mudah dijelaskan (level Semester 1).**
   - Hindari `extern`, `static_cast`, `numeric_limits`, `ostringstream`, template, OOP/class kompleks, atau abstraksi berlebihan.
   - Gunakan sintaks dasar: `int`, `string`, `struct`, `vector`, `map`, `to_string()`, `cin.ignore(1000, '\n')`, dan `getline`.
3. **Wajib lolos kompilasi tunggal tanpa warning:**
   - `g++ -Wall main.cpp -o main` harus selesai tanpa warning maupun error.

---

## 3. Pembagian Tugas & Struktur File

| Anggota | File / Lokasi | Fitur | Status |
| :--- | :--- | :--- | :--- |
| **Andre** | `deswan/menu_utama.cpp` | Menu Utama & Navigasi | Terintegrasi |
| **Jordi** | `jordy/daftar_film.cpp` | Daftar Film | Terintegrasi |
| **Yuni** | `yuni/cekdenahkursih.cpp` | Cek Denah Kursi (`tampilkanDenahKursi()`) | Terhubung ke menu pengunjung dan pembelian tiket |
| **Ardan** | `ardan/transaksi.cpp` | Pembelian Tiket & Validasi Kursi | Selesai & terhubung ke pembayaran |
| **Roy** | `Roy/makan_minum.cpp` | Beli Makan & Minum (F&B) | Selesai & terhubung ke pembayaran |
| **Rendra** | `rendra/pembayaran.cpp`, `rendra/menu_admin.cpp` | Pembayaran & Print Struk + Admin Menu | Selesai |
| **Data Bersama** | `data/*.cpp` | Utilitas & Model Data Global | Selesai |
| **Entry Point** | `main.cpp` | Penghubung semua modul `.cpp` | Memanggil `menuUtama()` |

> **Aturan kolaborasi:** Jangan mengubah file milik anggota lain kecuali diminta secara eksplisit.

---

## 4. Arsitektur & Aturan Korelasi Data

1. **Pesanan vs Transaksi**
   - `pesananAktif` (`data/data_pesanan.cpp`) adalah **keranjang sementara** sebelum dibayar. Selama di sini, kursi **belum terkunci**.
   - `riwayatTransaksi` (`data/data_transaksi.cpp`) menyimpan **transaksi lunas/final**. Pengecekan kursi (`isKursiTerisi()`) hanya membaca `riwayatTransaksi`.

2. **Keranjang Gabungan (Tiket + F&B)**
   - **Jangan** memanggil `resetPesanan(pesananAktif)` di awal fitur Beli Tiket atau Beli F&B, agar pengunjung bisa menggabungkan Tiket dan F&B dalam satu kali pembayaran.

3. **Pembayaran Terpusat**
   - Hanya `rendra/pembayaran.cpp` (`fiturPembayaran()`) yang boleh memanggil `simpanTransaksi()` dan `cetakStruk()`.

4. **Snapshot Transaksi (Wajib Dijaga)**
   - `struct Transaksi` menyimpan *snapshot* saat lunas: `judulFilm`, `studioFilm`, `totalTiket`, `totalFnB`, dan `totalBayar`.
   - Laporan Admin (`prosesRekapPenjualan()` dan `prosesTotalPendapatan()`) wajib membaca field *snapshot* tersebut agar perubahan harga studio atau penghapusan film oleh Admin tidak mengubah catatan transaksi lama.

5. **ID Film Unik**
   - `buatIdFilm()` di `rendra/menu_admin.cpp` menaikkan `counterFilm` mulai setelah `F05` (`F06`, `F07`, dst.) dan tidak memakai ulang ID film yang sudah dihapus agar tidak bentrok dengan riwayat kursi di transaksi lama.

6. **Urutan `#include` (DAG, Tanpa Siklus)**
   ```text
   data/universal.cpp
   data/data_film.cpp
   data/data_makanan.cpp
         │
         ▼
   data/data_pesanan.cpp
         │
         ▼
   data/data_transaksi.cpp
         │
         ▼
   jordy/daftar_film.cpp, rendra/pembayaran.cpp
         │
         ▼
   yuni/cekdenahkursih.cpp
         │
         ▼
   Roy/makan_minum.cpp, ardan/transaksi.cpp, rendra/menu_admin.cpp
         │
         ▼
   deswan/menu_utama.cpp
         │
         ▼
      main.cpp
   ```

---

## 5. Kredensial & Data Awal
- **Login Admin** (`loginAdmin()` di `rendra/menu_admin.cpp`): username `admin`, password `admin123` (maksimal 3 kali percobaan).
- **Data Dummy `riwayatTransaksi`** (`data/data_transaksi.cpp`):
  - `T001`: Film `F01` (*Dune: Part Two*, `Studio 1 (IMAX)`), kursi `A1, A2`, F&B `M01 x1`, total `Rp 155.000` (tunai `200.000`, kembali `45.000`).
  - `T002`: Film `F02` (*Agak Laen*, `Studio 2 (Reguler)`), kursi `A3`, F&B `M02 x2`, total `Rp 110.000` (tunai `150.000`, kembali `40.000`).

---

## 6. Perintah Build & Verifikasi
```bash
g++ -Wall main.cpp -o main
./main
find . -name '*.h' -not -path '*/.git*'   # Harus kosong (tidak ada file .h)
```
