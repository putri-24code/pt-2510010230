// reservasi_ruang_kampus.cpp: kerangka tahap 1 tugas besar, netral tema. Ganti nama struct,
// ruang, menu, dan fungsi sesuai rancangan top-down milikmu; jangan menulis kode
// sebelum rancangan selesai. Semua fungsi stub; warning hilang saat fungsi dirinci.
// Pertemuan 15 Pemrograman Terstruktur.
#include <fstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

const int MAKS = 100;                           // daya tampung larik
const string BERKAS = "reservasi.txt";          // ganti sesuai tema, misal aset.txt
const int JUMLAH_RUANG = 5;

// TODO rancangan bagian 2: satu kotak per catatan. Ganti nama dan ruangnya sesuai tema.
struct Reservasi {
    string namaRuang;
    int kapasitas;
    string tanggal;       // Format YYYY-MM-DD
    int jamMulai;         // Jam penuh, 7 sampai 21
    int jamSelesai;       // Harus lebih besar dari jamMulai
    string peminjam;
    int jumlahPeserta;
};

const string NAMA_RUANG[JUMLAH_RUANG] = {
    "Ruang Rapat A", "Ruang Rapat B", "Lab Komputer 1",
    "Lab Komputer 2", "Aula Kampus"
};
const int KAPASITAS_RUANG[JUMLAH_RUANG] = {20, 15, 30, 30, 100};

// Pembantu umum (dipakai dari banyak tempat)
int bacaBulat(string label, int bawah, int atas);
// TODO rancangan bagian 3 dan 4: satu prototipe per kotak pada bagan hierarki
string bacaTeks(string label);
string bacaTanggal(string label);
bool tanggalSah(const string& tanggal);
bool tanggalKabisat(int tahun);
int jumlahHariBulan(int bulan, int tahun);
int cariIndeksRuang(const string& namaRuang);
bool adaBentrok(const Reservasi daftar[], int jumlah, string namaRuang,
                string tanggal, int jamMulai, int jamSelesai, int abaikan);
void tampilkanRuang();
void pesanRuang(Reservasi daftar[], int& jumlah);
void batalkanReservasi(Reservasi daftar[], int& jumlah);
void tampilkanJadwalHariIni(const Reservasi daftar[], int jumlah);
void cariReservasi(const Reservasi daftar[], int jumlah);
// Berkas (Pertemuan 14): wajib ada di Pertemuan 16
int muatDaftar(Reservasi daftar[], string nama_berkas);
bool simpanDaftar(const Reservasi daftar[], int jumlah, string nama_berkas);
void tampilkanSatuReservasi(const Reservasi& data, int nomor);

int main() {
    Reservasi daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);

    cout << "====================================\n";
    cout << "       RESERVASI RUANG KAMPUS\n";  // TODO: judul sesuai tema
    cout << "====================================\n";
    if (jumlah > 0) {
        cout << "Berhasil memuat " << jumlah << " reservasi dari "
             << BERKAS << ".\n";
    } else {
        cout << "Belum ada data reservasi. Silakan mulai membuat reservasi.\n";
    }

    int pilihan = 0;
    do {
        cout << "\n--------------- MENU ---------------\n";
        cout << "1. Daftar ruang\n";            // TODO: nama menu sesuai tema
        cout << "2. Pesan ruang\n";
        cout << "3. Batalkan reservasi\n";
        cout << "4. Jadwal hari ini\n";
        cout << "5. Cari reservasi (fitur tambahan)\n";
        cout << "0. Simpan dan keluar\n";
        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1:
                tampilkanRuang();
                break;
            case 2:
                pesanRuang(daftar, jumlah);
                break;
            case 3:
                batalkanReservasi(daftar, jumlah);
                break;
            case 4:
                tampilkanJadwalHariIni(daftar, jumlah);
                break;
            case 5:
                cariReservasi(daftar, jumlah);
                break;
            case 0:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Data berhasil disimpan ke " << BERKAS
                         << ". Program selesai.\n";
                } else {
                    cout << "Gagal menyimpan data ke " << BERKAS << ".\n";
                }
                break;
        }
    } while (pilihan != 0);

    return 0;
}

// Pola Pertemuan 7 dan 11: bilangan bulat dalam rentang sampai sah, buang sisa baris.
int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    string masukan;
    while (true) {
        cout << label << " (" << bawah << "-" << atas << "): ";
        if (!getline(cin, masukan)) {
            cout << "\nMasukan berakhir. Program dihentikan.\n";
            return 0;
        }

        stringstream pembaca(masukan);
        char sisa = '\0';
        if ((pembaca >> nilai) && !(pembaca >> sisa) &&
            nilai >= bawah && nilai <= atas) {
            return nilai;
        }
        cout << "Masukan tidak valid. Masukkan satu bilangan bulat dalam "
             << "rentang " << bawah << " sampai " << atas << ".\n";
    }
}

// ---------- Stub: ganti satu per satu sesuai rencana tahap ----------
string bacaTeks(string label) {
    string teks;
    do {
        cout << label;
        if (!getline(cin, teks)) {
            return "";
        }
        if (teks.find_first_not_of(" \t\r\n\f\v") == string::npos) {
            cout << "Teks tidak boleh kosong. Coba lagi.\n";
            teks.clear();
        } else if (teks.find('|') != string::npos) {
            cout << "Karakter | tidak boleh digunakan. Coba lagi.\n";
            teks.clear();
        }
    } while (teks.empty());
    return teks;
}

bool tanggalKabisat(int tahun) {
    return (tahun % 400 == 0) || (tahun % 4 == 0 && tahun % 100 != 0);
}

int jumlahHariBulan(int bulan, int tahun) {
    const int HARI[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && tanggalKabisat(tahun)) {
        return 29;
    }
    return HARI[bulan - 1];
}

bool tanggalSah(const string& tanggal) {
    if (tanggal.size() != 10 || tanggal[4] != '-' || tanggal[7] != '-') {
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        if (i != 4 && i != 7 && (tanggal[i] < '0' || tanggal[i] > '9')) {
            return false;
        }
    }
    int tahun = stoi(tanggal.substr(0, 4));
    int bulan = stoi(tanggal.substr(5, 2));
    int hari = stoi(tanggal.substr(8, 2));
    if (tahun < 2020 || bulan < 1 || bulan > 12) {
        return false;
    }
    return hari >= 1 && hari <= jumlahHariBulan(bulan, tahun);
}

string bacaTanggal(string label) {
    string tanggal;
    do {
        tanggal = bacaTeks(label);
        if (tanggal.empty()) {
            return "";
        }
        if (!tanggalSah(tanggal)) {
            cout << "Tanggal tidak sah. Gunakan format YYYY-MM-DD "
                 << "dan tanggal kalender yang benar.\n";
        }
    } while (!tanggalSah(tanggal));
    return tanggal;
}

int cariIndeksRuang(const string& namaRuang) {
    for (int i = 0; i < JUMLAH_RUANG; ++i) {
        if (NAMA_RUANG[i] == namaRuang) {
            return i;
        }
    }
    return -1;
}

bool adaBentrok(const Reservasi daftar[], int jumlah, string namaRuang,
                string tanggal, int jamMulai, int jamSelesai, int abaikan) {
    for (int i = 0; i < jumlah; ++i) {
        if (i != abaikan && daftar[i].namaRuang == namaRuang &&
            daftar[i].tanggal == tanggal &&
            jamMulai < daftar[i].jamSelesai &&
            jamSelesai > daftar[i].jamMulai) {
            return true;
        }
    }
    return false;
}

void tampilkanRuang() {
    cout << "\n========== DAFTAR RUANG ==========\n";
    cout << left << setw(5) << "No" << setw(22) << "Nama ruang"
         << "Kapasitas\n";
    for (int i = 0; i < JUMLAH_RUANG; ++i) {
        cout << left << setw(5) << i + 1 << setw(22) << NAMA_RUANG[i]
             << KAPASITAS_RUANG[i] << " orang\n";
    }
}

void pesanRuang(Reservasi daftar[], int& jumlah) {
    if (jumlah >= MAKS) {
        cout << "Data reservasi sudah penuh. Tidak dapat menambah reservasi.\n";
        return;
    }

    tampilkanRuang();
    int pilihanRuang = bacaBulat("Pilih nomor ruang", 1, JUMLAH_RUANG);
    int indeksRuang = pilihanRuang - 1;
    string tanggal = bacaTanggal("Tanggal reservasi (YYYY-MM-DD): ");
    if (tanggal.empty()) {
        cout << "Reservasi dibatalkan karena masukan berakhir.\n";
        return;
    }
    int jamMulai = bacaBulat("Jam mulai", 7, 21);
    int jamSelesai = bacaBulat("Jam selesai", jamMulai + 1, 22);
    string peminjam = bacaTeks("Nama peminjam: ");
    if (peminjam.empty()) {
        cout << "Reservasi dibatalkan karena masukan berakhir.\n";
        return;
    }
    int jumlahPeserta = bacaBulat("Jumlah peserta", 1,
                                  KAPASITAS_RUANG[indeksRuang]);
    if (jumlahPeserta == 0) {
        cout << "Reservasi dibatalkan karena masukan berakhir.\n";
        return;
    }

    if (adaBentrok(daftar, jumlah, NAMA_RUANG[indeksRuang], tanggal,
                   jamMulai, jamSelesai, -1)) {
        cout << "Reservasi ditolak: ruang sudah dipesan pada rentang waktu "
             << "tersebut.\n";
        return;
    }

    Reservasi baru;
    baru.namaRuang = NAMA_RUANG[indeksRuang];
    baru.kapasitas = KAPASITAS_RUANG[indeksRuang];
    baru.tanggal = tanggal;
    baru.jamMulai = jamMulai;
    baru.jamSelesai = jamSelesai;
    baru.peminjam = peminjam;
    baru.jumlahPeserta = jumlahPeserta;
    daftar[jumlah] = baru;
    ++jumlah;

    cout << "Reservasi berhasil ditambahkan.\n";
    tampilkanSatuReservasi(baru, jumlah);
}

void batalkanReservasi(Reservasi daftar[], int& jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada reservasi yang dapat dibatalkan.\n";
        return;
    }

    cout << "\n========== DAFTAR RESERVASI ==========\n";
    for (int i = 0; i < jumlah; ++i) {
        tampilkanSatuReservasi(daftar[i], i + 1);
    }
    int nomor = bacaBulat("Nomor reservasi yang dibatalkan", 1, jumlah);
    if (nomor == 0) {
        cout << "Pembatalan dihentikan karena masukan berakhir.\n";
        return;
    }
    int indeks = nomor - 1;
    for (int i = indeks; i < jumlah - 1; ++i) {
        daftar[i] = daftar[i + 1];
    }
    --jumlah;
    cout << "Reservasi nomor " << nomor << " berhasil dibatalkan.\n";
}

void tampilkanJadwalHariIni(const Reservasi daftar[], int jumlah) {
    time_t waktuSekarang = time(nullptr);
    tm* waktuLokal = localtime(&waktuSekarang);
    if (waktuLokal == nullptr) {
        cout << "Tanggal sistem tidak dapat dibaca.\n";
        return;
    }

    ostringstream pembentukTanggal;
    pembentukTanggal << setw(4) << setfill('0')
                     << waktuLokal->tm_year + 1900 << '-'
                     << setw(2) << setfill('0') << waktuLokal->tm_mon + 1 << '-'
                     << setw(2) << setfill('0') << waktuLokal->tm_mday;
    string hariIni = pembentukTanggal.str();

    cout << "\n========== JADWAL HARI INI: " << hariIni << " ==========\n";
    bool ditemukan = false;
    for (int i = 0; i < jumlah; ++i) {
        if (daftar[i].tanggal == hariIni) {
            tampilkanSatuReservasi(daftar[i], i + 1);
            ditemukan = true;
        }
    }
    if (!ditemukan) {
        cout << "Tidak ada reservasi pada hari ini.\n";
    }
}

void cariReservasi(const Reservasi daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada data reservasi untuk dicari.\n";
        return;
    }
    string kataKunci = bacaTeks("Masukkan nama peminjam atau ruang: ");
    bool ditemukan = false;
    for (int i = 0; i < jumlah; ++i) {
        if (daftar[i].peminjam.find(kataKunci) != string::npos ||
            daftar[i].namaRuang.find(kataKunci) != string::npos) {
            tampilkanSatuReservasi(daftar[i], i + 1);
            ditemukan = true;
        }
    }
    if (!ditemukan) {
        cout << "Reservasi dengan kata kunci tersebut tidak ditemukan.\n";
    }
}

void tampilkanSatuReservasi(const Reservasi& data, int nomor) {
    cout << "\nReservasi #" << nomor << '\n';
    cout << "Ruang       : " << data.namaRuang << '\n';
    cout << "Kapasitas   : " << data.kapasitas << " orang\n";
    cout << "Tanggal     : " << data.tanggal << '\n';
    cout << "Waktu       : " << data.jamMulai << ".00 - "
         << data.jamSelesai << ".00\n";
    cout << "Peminjam    : " << data.peminjam << '\n';
    cout << "Peserta     : " << data.jumlahPeserta << " orang\n";
}

int muatDaftar(Reservasi daftar[], string nama_berkas) {
    ifstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return 0;
    }

    int jumlah = 0;
    string baris;
    while (jumlah < MAKS && getline(berkas, baris)) {
        stringstream pemisah(baris);
        string namaRuang, kapasitasTeks, tanggal, mulaiTeks;
        string selesaiTeks, peminjam, pesertaTeks, sisa;
        if (!getline(pemisah, namaRuang, '|') ||
            !getline(pemisah, kapasitasTeks, '|') ||
            !getline(pemisah, tanggal, '|') ||
            !getline(pemisah, mulaiTeks, '|') ||
            !getline(pemisah, selesaiTeks, '|') ||
            !getline(pemisah, peminjam, '|') ||
            !getline(pemisah, pesertaTeks) ||
            getline(pemisah, sisa)) {
            continue;
        }

        try {
            int kapasitas = stoi(kapasitasTeks);
            int mulai = stoi(mulaiTeks);
            int selesai = stoi(selesaiTeks);
            int peserta = stoi(pesertaTeks);
            int indeksRuang = cariIndeksRuang(namaRuang);
            if (indeksRuang == -1 || kapasitas != KAPASITAS_RUANG[indeksRuang] ||
                !tanggalSah(tanggal) || mulai < 7 || selesai > 22 ||
                selesai <= mulai || peserta < 1 || peserta > kapasitas ||
                peminjam.empty() || adaBentrok(daftar, jumlah, namaRuang,
                                               tanggal, mulai, selesai, -1)) {
                continue;
            }
            daftar[jumlah] = {namaRuang, kapasitas, tanggal, mulai,
                              selesai, peminjam, peserta};
            ++jumlah;
        } catch (...) {
            // Baris rusak dilewati agar data lain tetap dapat dimuat.
        }
    }
    berkas.close();
    return jumlah;                              // Pertemuan 16: pola muatDaftar P14
}

bool simpanDaftar(const Reservasi daftar[], int jumlah, string nama_berkas) {
    ofstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return false;
    }
    for (int i = 0; i < jumlah; ++i) {
        berkas << daftar[i].namaRuang << '|'
               << daftar[i].kapasitas << '|'
               << daftar[i].tanggal << '|'
               << daftar[i].jamMulai << '|'
               << daftar[i].jamSelesai << '|'
               << daftar[i].peminjam << '|'
               << daftar[i].jumlahPeserta << '\n';
    }
    bool berhasil = berkas.good();
    berkas.close();
    return berhasil;                            // Pertemuan 16: pola simpanDaftar P14
}
