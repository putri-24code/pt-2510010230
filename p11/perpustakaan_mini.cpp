#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int MAKS_BUKU = 10;

void tampilkanBuku(const string judul[], const string pengarang[], const bool tersedia[], int jumlah);
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah);
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah);
void cariBuku(const string judul[], const string pengarang[], const bool tersedia[], int jumlah);
int bacaBulat(string label, int bawah, int atas);
int cariIndeksJudul(const string judul[], int jumlah, string kataKunci);

int main() {
    string judul[MAKS_BUKU] = {
        "Laskar Pelangi", "Bumi", "Negeri 5 Menara", "Ronggeng Dukuh Paruk", "Pulang"
    };
    string pengarang[MAKS_BUKU] = {
        "Andrea Hirata", "Tere Liye", "Ahmad Fuadi", "Ahmad Tohari", "Tere Liye"
    };
    bool tersedia[MAKS_BUKU] = {true, true, true, true, true};
    int jumlah_buku = 5;

    int pilihan = 0;
    do {
        cout << "\n=== Perpustakaan Mini ===\n";
        cout << "1. Daftar buku\n";
        cout << "2. Pinjam buku\n";
        cout << "3. Kembalikan buku\n";
        cout << "4. Cari judul buku\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 2:
                pinjamBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 3:
                kembalikanBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 4:
                cariBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            default:
                cout << "Program perpustakaan ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);
    return 0;
}

void tampilkanBuku(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    cout << "\nNo  Judul                   Pengarang              Status\n";
    for (int i = 0; i < jumlah; i++) {
        cout << setw(2) << i + 1 << "  " << left << setw(24) << judul[i]
             << setw(23) << pengarang[i]
             << (tersedia[i] ? "Tersedia" : "Dipinjam") << "\n";
    }
}
void cariBuku(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    string kataKunci;
    cout << "Masukkan judul buku: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, kataKunci);
    int indeks = cariIndeksJudul(judul, jumlah, kataKunci);
    if (indeks == -1) {
        cout << "Buku tidak ditemukan.\n";
    } else {
        cout << "Judul     : " << judul[indeks] << "\n";
        cout << "Pengarang : " << pengarang[indeks] << "\n";
        cout << "Status    : " << (tersedia[indeks] ? "Tersedia" : "Dipinjam") << "\n";
    }
}
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
        cin >> n;
    }
    return n;
}
int cariIndeksJudul(const string judul[], int jumlah, string kataKunci) {
    for (int i = 0; i < jumlah; i++) {
        if (judul[i] == kataKunci) {
            return i;
        }
    }
    return -1;
}

void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    tampilkanBuku(judul, pengarang, tersedia, jumlah);
    int nomor = bacaBulat("Nomor buku yang dipinjam", 1, jumlah);
    int i = nomor - 1;
    if (!tersedia[i]) {
        cout << "Buku \"" << judul[i] << "\" sedang dipinjam dan tidak tersedia.\n";
    } else {
        tersedia[i] = false;
        cout << "Peminjaman buku \"" << judul[i] << "\" berhasil.\n";
    }
}
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    tampilkanBuku(judul, pengarang, tersedia, jumlah);
    int nomor = bacaBulat("Nomor buku yang dikembalikan", 1, jumlah);
    int i = nomor - 1;
    if (tersedia[i]) {
        cout << "Buku \"" << judul[i] << "\" tidak sedang dipinjam.\n";
    } else {
        tersedia[i] = true;
        cout << "Pengembalian buku \"" << judul[i] << "\" berhasil.\n";
    }
}
