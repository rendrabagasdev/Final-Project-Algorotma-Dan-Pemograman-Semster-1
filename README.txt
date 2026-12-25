ABSOLUTE CINEMA
Sistem pemesanan dan kasir bioskop berbasis C++

Jalankan dari folder utama proyek. Cukup kompilasi main.cpp karena semua
modul .cpp sudah dihubungkan melalui #include.

Windows (MinGW)
    g++ -Wall main.cpp -o main.exe
    .\main.exe

macOS / Linux
    g++ -Wall main.cpp -o main
    ./main

Menu Pengunjung
1. Lihat daftar film dan jadwal.
2. Beli tiket. Masukkan ID film, jumlah tiket, dan kode kursi A1 sampai C5.
   Ketik 0 untuk membatalkan pilihan baru. Tiket untuk film yang sama
   ditambahkan ke pilihan lama. Pindah film memerlukan konfirmasi.
3. Tambahkan makanan dan minuman sampai 100 porsi per keranjang.
   Gunakan -1 untuk menghapus item berdasarkan ID.
4. Bayar tiket dan makanan sekaligus atau batalkan pesanan.
5. Cek denah kursi. [XX] berarti sudah terjual dan [**] berarti dipilih
   di keranjang saat ini. Kursi baru terkunci setelah pembayaran.
0. Kembali ke menu utama. Jika keranjang masih berisi pesanan, pilih
   y untuk mengosongkannya atau n untuk tetap di menu pengunjung.

Menu Admin
Kelola film, jadwal, harga studio, rekap penjualan dan total pendapatan.
Gunakan format jam 24 jam, misalnya 16:30. Jadwal berlaku setiap hari.
Film di studio yang sama boleh dimulai tepat ketika film sebelumnya selesai.

Masukkan satu jawaban per baris. Tulis nominal tanpa titik atau koma.
Semua data disimpan di memori dan kembali ke data awal saat program diulang.
