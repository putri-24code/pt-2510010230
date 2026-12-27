# Rancangan Top-Down: Reservasi Ruang Kampus

Nama / NPM: Putri 2510010230
Tema: Reservasi Ruang Kampus

## 1. Masalah dan pengguna

Program Reservasi Ruang Kampus membantu petugas atau pengelola kampus mencatat pemakaian ruang untuk kegiatan akademik maupun nonakademik. Pengguna dapat melihat daftar ruang dan kapasitasnya, membuat reservasi pada tanggal serta rentang jam tertentu, membatalkan reservasi, dan melihat jadwal berdasarkan tanggal sistem komputer saat program dijalankan. Program menolak pemesanan yang bertabrakan pada ruang dan tanggal yang sama, serta membatasi jumlah peserta sesuai kapasitas ruang. Data reservasi dimuat saat program dibuka dan disimpan ketika pengguna memilih menu 0.

## 2. Data yang disimpan

Satu catatan pada larik `daftar[MAKS]` adalah satu reservasi. `jumlah` menyatakan banyaknya reservasi yang sedang tersimpan.

| Ruang struct `Reservasi` | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `namaRuang` | `string` | Nama ruang yang dipesan | Tidak setelah dibuat |
| `kapasitas` | `int` | Kapasitas maksimum ruang | Tidak setelah dibuat |
| `tanggal` | `string` | Tanggal reservasi, format YYYY-MM-DD | Tidak setelah dibuat |
| `jamMulai` | `int` | Jam mulai (07 sampai 21) | Tidak setelah dibuat |
| `jamSelesai` | `int` | Jam selesai (lebih besar dari jam mulai, maksimal 22) | Tidak setelah dibuat |
| `peminjam` | `string` | Nama orang/unit peminjam | Tidak setelah dibuat |
| `jumlahPeserta` | `int` | Jumlah peserta (1 sampai kapasitas) | Tidak setelah dibuat |

Daftar ruang tetap disediakan oleh program melalui konstanta `NAMA_RUANG` dan `KAPASITAS_RUANG`: Ruang Rapat A (20), Ruang Rapat B (15), Lab Komputer 1 (30), Lab Komputer 2 (30), dan Aula Kampus (100).

**Format satu baris berkas `reservasi.txt`:**

`namaRuang|kapasitas|tanggal|jamMulai|jamSelesai|peminjam|jumlahPeserta`

Contoh satu baris:

`Ruang Rapat A|20|2027-01-05|8|10|BEM Fakultas|15`

Kolom teks tidak boleh berisi karakter `|`, karena karakter tersebut menjadi pemisah kolom. Nama ruang dan peminjam boleh mengandung spasi.

## 3. Bagan hierarki

```text
main
 |- muatDaftar
 |   |- cariIndeksRuang
 |   |- tanggalSah
 |   |   |- tanggalKabisat
 |   |   |- jumlahHariBulan
 |   |- adaBentrok
 |- bacaBulat
 |- tampilkanRuang
 |- pesanRuang
 |   |- tampilkanRuang
 |   |- bacaBulat
 |   |- bacaTanggal
 |   |   |- bacaTeks
 |   |   |- tanggalSah
 |   |       |- tanggalKabisat
 |   |       |- jumlahHariBulan
 |   |- bacaTeks
 |   |- bacaBulat
 |   |- adaBentrok
 |   |- tampilkanSatuReservasi
 |- batalkanReservasi
 |   |- tampilkanSatuReservasi
 |   |- bacaBulat
 |- tampilkanJadwalHariIni
 |   |- tampilkanSatuReservasi
 |- cariReservasi                 (fitur tambahan P16)
 |   |- bacaTeks
 |   |- tampilkanSatuReservasi
 |- simpanDaftar
```

Fungsi `cariIndeksRuang` dipakai oleh `pesanRuang` dan `muatDaftar`. `adaBentrok` dipakai oleh `pesanRuang` dan `muatDaftar`. Fungsi pembantu tersebut ditampilkan sebagai fungsi tingkat bawah pada tabel agar seluruh fungsi dalam kode tercatat.

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter (const?) | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main()` | Memuat data, menampilkan menu berulang, memanggil satu fungsi untuk setiap pilihan, lalu menyimpan saat keluar | - | `int` | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat yang harus berada dalam rentang | `string`, `int`, `int` | `int` | 1 |
| `bacaTeks(label)` | Membaca teks yang tidak kosong dan menolak karakter pemisah berkas | `string` | `string` | 2 |
| `bacaTanggal(label)` | Meminta tanggal dengan format dan tanggal kalender yang sah | `string` | `string` | 2 |
| `tanggalSah(tanggal)` | Memeriksa format serta validitas tanggal kalender | `const string&` | `bool` | 2 |
| `tanggalKabisat(tahun)` | Memeriksa apakah tahun merupakan tahun kabisat | `int` | `bool` | 2 |
| `jumlahHariBulan(bulan, tahun)` | Menghasilkan jumlah hari dalam suatu bulan | `int`, `int` | `int` | 2 |
| `cariIndeksRuang(namaRuang)` | Mencari indeks ruang pada daftar ruang tetap | `const string&` | `int` | 2 |
| `adaBentrok(daftar, jumlah, ...)` | Memeriksa bentrok waktu pada ruang dan tanggal yang sama | `const Reservasi[]`, `int`, data pencarian | `bool` | 2 |
| `tampilkanRuang()` | Menampilkan nama dan kapasitas semua ruang | - | `void` | 2 |
| `pesanRuang(daftar, jumlah)` | Memvalidasi masukan dan menambahkan reservasi jika tidak bentrok | `Reservasi[]`, `int&` | `void` | 2 |
| `batalkanReservasi(daftar, jumlah)` | Menghapus reservasi yang dipilih dan merapatkan larik | `Reservasi[]`, `int&` | `void` | 2 |
| `tampilkanJadwalHariIni(daftar, jumlah)` | Menampilkan reservasi yang tanggalnya sama dengan tanggal sistem komputer | `const Reservasi[]`, `int` | `void` | 2 |
| `cariReservasi(daftar, jumlah)` | Mencari reservasi berdasarkan bagian nama peminjam atau nama ruang | `const Reservasi[]`, `int` | `void` | 3 |
| `tampilkanSatuReservasi(data, nomor)` | Menampilkan rincian satu reservasi | `const Reservasi&`, `int` | `void` | 2 |
| `muatDaftar(daftar, nama_berkas)` | Membaca baris berkas, memeriksa data, lalu memuat catatan yang sah | `Reservasi[]`, `string` | `int` | 3 |
| `simpanDaftar(daftar, jumlah, nama_berkas)` | Menulis semua reservasi ke berkas teks | `const Reservasi[]`, `int`, `string` | `bool` | 3 |

## 5. Rencana tahap

1. **Tahap 1 (Pertemuan 15, kerangka):** Mengganti `struct Catatan` menjadi `struct Reservasi`, menyesuaikan konstanta, menu, prototipe, dan bagan. `main` memakai `do-while` dan `switch`; semua fungsi disediakan sesuai rancangan.
2. **Tahap 2 (Pertemuan 15, fitur inti):** Membuat daftar ruang, pemesanan dengan validasi kapasitas dan pemeriksaan bentrok, pembatalan reservasi, serta tampilan jadwal berdasarkan tanggal. Menguji kasus normal dan masukan salah.
3. **Tahap 3 (Pertemuan 16):** Menambahkan pemuatan dan penyimpanan `reservasi.txt`, memvalidasi baris saat dimuat, dan menambahkan fitur pencarian reservasi berdasarkan nama ruang atau peminjam.

## 6. Uji yang direncanakan

- **Jalan normal:** Pesan Ruang Rapat A pada tanggal sistem komputer pukul 08–10 untuk 15 peserta. Reservasi harus berhasil dan muncul pada menu jadwal hari ini.
- **Salah tipe:** Masukkan `abc` pada pilihan menu atau jumlah peserta. Program harus menolak masukan, menampilkan pesan, dan meminta ulang tanpa berhenti atau berputar tanpa henti.
- **Batas:** Masukkan jumlah peserta melebihi kapasitas ruang, jam selesai sama dengan jam mulai, dan reservasi yang bertabrakan. Semua harus ditolak. Daftar penuh juga harus ditangani.
- **Berkas:** Buat reservasi, pilih 0, pastikan `reservasi.txt` terbentuk, lalu jalankan program lagi. Data harus dimuat dan tetap tampil.
