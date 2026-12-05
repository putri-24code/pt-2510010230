# Rancangan Top-Down: Perpustakaan Mini

Rancangan ini dibuat sebelum program ditulis. Kode dikembangkan bertahap mengikuti keputusan pada rancangan ini.

## 1. Masalah dan pengguna

Petugas perpustakaan kecil perlu mencatat buku yang tersedia, melayani peminjaman dan pengembalian, serta membantu pengunjung mencari judul buku. Program digunakan oleh satu petugas pada satu komputer melalui terminal. Program dianggap selesai ketika petugas memilih menu keluar; selama program berjalan, status ketersediaan buku berubah sesuai transaksi.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu buku)

| Larik/variabel | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `judul[MAKS_BUKU]` | `string` | Judul buku | Tidak |
| `pengarang[MAKS_BUKU]` | `string` | Nama pengarang | Tidak |
| `tersedia[MAKS_BUKU]` | `bool` | `true` tersedia, `false` sedang dipinjam | Ya |
| `jumlah_buku` | `int` | Banyak buku terpakai (5 dari kapasitas 10) | Tidak |

Ketiga larik sejajar: indeks yang sama pada `judul`, `pengarang`, dan `tersedia` menjelaskan satu buku.

## 3. Bagan hierarki

```text
main
 |- tampilkanBuku
 |- pinjamBuku
 |    |- tampilkanBuku
 |    |- bacaBulat
 |- kembalikanBuku
 |    |- tampilkanBuku
 |    |- bacaBulat
 |- cariBuku
      |- cariIndeksJudul
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menampilkan menu utama berulang dan memanggil fungsi sesuai pilihan | - | `int` (0) | 1 |
| `tampilkanBuku(judul, pengarang, tersedia, jumlah)` | Mencetak daftar buku, pengarang, dan status | Tiga larik `const`, jumlah | `void` | 2 |
| `pinjamBuku(judul, pengarang, tersedia, jumlah)` | Meminjam satu buku yang masih tersedia berdasarkan nomor pilihan | Judul/pengarang `const`; tersedia diubah | `void` | 3 |
| `kembalikanBuku(judul, pengarang, tersedia, jumlah)` | Mengubah status buku terpilih menjadi tersedia | Judul/pengarang `const`; tersedia diubah | `void` | 3 |
| `cariBuku(judul, pengarang, tersedia, jumlah)` | Mencari buku berdasarkan judul dan menampilkan hasilnya | Semua larik `const`, jumlah | `void` | 2 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai input sah | Label dan batas rentang | `int` yang sah | 2 |
| `cariIndeksJudul(judul, jumlah, kataKunci)` | Mengembalikan indeks judul yang sama persis atau -1 jika tidak ditemukan | Judul `const`, jumlah, kata kunci | `int` indeks | 2 |

## 5. Rencana tahap

1. **Tahap 1 (kerangka):** `main` lengkap dengan menu berulang dan seluruh fungsi masih stub. Program dibangun dan dijalankan untuk memeriksa struktur menu.
2. **Tahap 2:** `tampilkanBuku`, `cariBuku`, `cariIndeksJudul`, dan `bacaBulat` dirinci. Daftar dan pencarian dapat digunakan; peminjaman dan pengembalian masih stub.
3. **Tahap 3:** `pinjamBuku` dan `kembalikanBuku` dirinci. Semua fitur selesai dan status buku berubah sesuai transaksi.

## 6. Uji yang direncanakan

- Daftar buku menampilkan lima buku dengan status awal tersedia.
- Pinjam buku nomor 1: berhasil dan status menjadi Dipinjam. Mencoba meminjamnya lagi ditolak.
- Kembalikan buku nomor 1: berhasil dan status kembali Tersedia.
- Cari judul `Laskar Pelangi`: data buku tampil. Cari judul yang tidak ada: muncul pesan buku tidak ditemukan.
- Masukkan `abc`, nomor 0, atau nomor di atas jumlah buku ketika memilih nomor: input ditolak dan diminta ulang tanpa mengakses indeks di luar larik.
