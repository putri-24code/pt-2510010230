# Catatan Singkat Tugas Besar: Reservasi Ruang Kampus

Nama / NPM: Putri 2510010230
Tema: Reservasi Ruang Kampus
Berkas: `reservasi_ruang_kampus.cpp`, `reservasi.txt`
Tautan GitHub (folder tugas_besar): [isi setelah push]
Tautan video demo (YouTube, tidak publik): [isi setelah merekam]
Nomor kartu tantangan: [isi setelah kartu diumumkan]

## 1. Apa yang dikerjakan program

Program ini membantu petugas kampus mencatat penggunaan ruang. Fitur yang tersedia adalah melihat daftar ruang, memesan ruang dengan pemeriksaan bentrok dan kapasitas, membatalkan reservasi, melihat jadwal berdasarkan tanggal sistem komputer, serta mencari reservasi berdasarkan nama ruang atau peminjam.

## 2. Cara kerja singkat

- Data: `struct Reservasi` berisi nama ruang, kapasitas, tanggal, jam mulai, jam selesai, nama peminjam, dan jumlah peserta. Data disimpan pada `daftar[MAKS]` dengan `jumlah` sebagai jumlah catatan terpakai.
- Alur: program memanggil `muatDaftar` saat dibuka, menampilkan menu berulang dengan `do-while` dan `switch`, lalu memanggil `simpanDaftar` ketika pilihan 0 dipilih.
- Fungsi inti (Pertemuan 15): daftar ruang, pesan ruang dengan cek bentrok, batalkan reservasi, dan jadwal tanggal yang dipilih sebagai hari ini.
- Fitur tambahan (Pertemuan 16): pencarian reservasi berdasarkan nama ruang atau peminjam.
- Berkas: satu baris `reservasi.txt` menggunakan pemisah `|`; nama ruang dan peminjam dapat mengandung spasi.

## 3. Yang berubah dari Pertemuan 15 ke Pertemuan 16

Versi akhir menambahkan pemuatan dan penyimpanan data ke `reservasi.txt`, serta fitur pencarian reservasi. Validasi tanggal kalender, kapasitas peserta, rentang jam, dan bentrok jadwal diterapkan agar data yang tidak sah tidak masuk ke daftar.

## 4. Uji yang dilakukan dan hasilnya

| Uji | Masukan | Hasil yang diharapkan | Hasil sebenarnya |
|---|---|---|---|
| Jalan normal | Pesan ruang pada tanggal dan jam kosong | Reservasi berhasil ditambahkan | Lulus: data reservasi tampil kembali pada hasil pencarian. |
| Salah tipe | `abc` pada pilihan menu | Ditolak dan diminta ulang | Lulus: muncul pesan masukan tidak valid dan program meminta ulang. |
| Batas kapasitas | Peserta melebihi kapasitas Aula, lalu masukkan 100 | Jumlah di luar kapasitas ditolak | Lulus: 101 ditolak, 100 diterima. |
| Bentrok | Pesan ruang dan tanggal sama dengan rentang waktu beririsan | Reservasi kedua ditolak | Lulus: pesan bentrok ditampilkan. |
| Berkas | Simpan, tutup, lalu buka lagi | Data dimuat kembali | Lulus: satu reservasi uji berhasil dimuat kembali. |
| Pembatalan | Pilih nomor reservasi yang ada | Data dihapus dari daftar | Lulus: reservasi berhasil dibatalkan. |

## 5. Yang belum selesai atau masih salah

Program berhasil dibangun dengan perintah baseline tanpa error dan warning pada lingkungan pengujian. Pengujian interaktif di atas dilakukan; jalankan kembali pada komputer sendiri sebelum demo. Program memakai tanggal sistem lokal untuk menu jadwal hari ini. Pastikan jam/tanggal komputer benar.

## 6. Deklarasi penggunaan AI
 
 Label AI 0
