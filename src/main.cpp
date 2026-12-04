// src/main.cpp
#include "buku.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

int bacaAngka(const string& pesan) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "Input tidak valid! Masukkan angka.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    const string FILE_DATA = "data/buku.txt";
    vector<Buku> daftarBuku;

    muatData(daftarBuku, FILE_DATA);

    int pilihan = 0;
    do {
        cout << "\nSISTEM PERPUSTAKAAN MINI\n";
        cout << "1. Tambah Buku\n";
        cout << "2. Tampilkan Semua Buku\n";
        cout << "3. Cari Buku (Judul)\n";
        cout << "4. Ubah Stok Buku\n";
        cout << "5. Hapus Buku (Kode)\n";
        cout << "6. Urutkan Buku (Judul A-Z)\n";
        cout << "7. Simpan & Keluar\n";

        pilihan = bacaAngka("Pilih menu (1-7): ");

        if (pilihan == 1) {
            Buku b;
            cout << "Masukkan kode buku  : ";
            getline(cin, b.kode);
            cout << "Masukkan judul buku : ";
            getline(cin, b.judul);

            do {
                b.stok = bacaAngka("Masukkan jumlah stok: ");
                if (b.stok < 0) {
                    cout << "Stok tidak boleh negatif.\n";
                }
            } while (b.stok < 0);

            if (tambahBuku(daftarBuku, b)) {
                simpanData(daftarBuku, FILE_DATA);
                cout << "Buku berhasil ditambahkan dan disimpan.\n";
            } else {
                cout << "Gagal: Kode buku \"" << b.kode << "\" sudah terdaftar.\n";
            }

        } else if (pilihan == 2) {
            tampilkanSemua(daftarBuku);

        } else if (pilihan == 3) {
            string kataKunci;
            cout << "Masukkan kata kunci judul: ";
            getline(cin, kataKunci);
            cariBukuJudul(daftarBuku, kataKunci);

        } else if (pilihan == 4) {
            string kode;
            cout << "Masukkan kode buku yang akan diubah: ";
            getline(cin, kode);

            if (cariIndeksKode(daftarBuku, kode) == -1) {
                cout << "Data tidak ditemukan.\n";
            } else {
                int stokBaru;
                do {
                    stokBaru = bacaAngka("Masukkan stok baru: ");
                    if (stokBaru < 0) {
                        cout << "Stok tidak boleh negatif.\n";
                    }
                } while (stokBaru < 0);

                ubahStok(daftarBuku, kode, stokBaru);
                simpanData(daftarBuku, FILE_DATA);
                cout << "Stok berhasil diperbarui.\n";
            }

        } else if (pilihan == 5) {
            string kode;
            cout << "Masukkan kode buku yang akan dihapus: ";
            getline(cin, kode);

            if (hapusBuku(daftarBuku, kode)) {
                simpanData(daftarBuku, FILE_DATA);
                cout << "Buku dengan kode \"" << kode << "\" berhasil dihapus.\n";
            } else {
                cout << "Data tidak ditemukan.\n";
            }

        } else if (pilihan == 6) {
            if (daftarBuku.empty()) {
                cout << "Belum ada data buku untuk diurutkan.\n";
            } else {
                urutkanBukuJudul(daftarBuku);
                simpanData(daftarBuku, FILE_DATA);
                cout << "Daftar buku berhasil diurutkan berdasarkan judul (A-Z):\n";
                tampilkanSemua(daftarBuku);
            }

        } else if (pilihan == 7) {
            simpanData(daftarBuku, FILE_DATA);
            cout << "Data tersimpan. Program selesai.\n";

        } else {
            cout << "Pilihan menu tidak tersedia (pilih 1-7).\n";
        }

    } while (pilihan != 7);

    return 0;
}