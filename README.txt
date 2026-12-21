ABSOLUTE CINEMA - UJI MENU UTAMA

Isi folder:
- deswan/menu_utama.cpp : kode menu utama
- menu_stub.cpp         : fungsi sementara untuk menu Pengunjung dan Admin
- main.cpp              : titik awal program untuk pengujian

Cara menguji di Windows:
1. Buka terminal pada folder ini.
2. Jalankan:
   g++ -Wall -Wextra main.cpp deswan/menu_utama.cpp menu_stub.cpp -o absolute_cinema.exe
3. Jalankan:
   .\absolute_cinema.exe

Catatan:
- menu_stub.cpp hanya digunakan agar menu utama dapat dites sendiri.
- Saat integrasi ke project kelompok, jangan sertakan menu_stub.cpp jika fungsi
  menuPengunjung() dan menuAdmin() sudah disediakan modul asli.
- Pastikan hanya ada satu fungsi main() di seluruh project.
- system("cls") ditujukan untuk terminal Windows.
