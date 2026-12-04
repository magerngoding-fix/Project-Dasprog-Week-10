// src/buku.cpp
#include "buku.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

// Fungsi bantu internal untuk mengubah string menjadi huruf kecil
static string keHurufKecil(const string& teks) {
    string hasil = teks;
    for (char& c : hasil) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return hasil;
}

void muatData(vector<Buku>& data, const string& namaFile) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        return;
    }

    data.clear();
    string baris;
    while (getline(file, baris)) {
        if (baris.empty()) continue;

        stringstream ss(baris);
        string kode, judul, stokStr;

        if (getline(ss, kode, '|') && getline(ss, judul, '|') && getline(ss, stokStr)) {
            try {
                int stok = stoi(stokStr);
                data.push_back({kode, judul, stok});
            } catch (...) {
                // Lewati baris jika format angka rusak
            }
        }
    }
    file.close();
}

void simpanData(const vector<Buku>& data, const string& namaFile) {
    ofstream file(namaFile);
    if (!file.is_open()) {
        cout << "[Peringatan] Gagal membuka file " << namaFile
             << ". Pastikan folder 'data' sudah dibuat.\n";
        return;
    }

    for (const auto& b : data) {
        file << b.kode << "|" << b.judul << "|" << b.stok << "\n";
    }
    file.close();
}

int cariIndeksKode(const vector<Buku>& data, const string& kode) {
    for (size_t i = 0; i < data.size(); ++i) {
        if (data[i].kode == kode) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool tambahBuku(vector<Buku>& data, const Buku& b) {
    if (cariIndeksKode(data, b.kode) != -1) {
        return false;
    }
    data.push_back(b);
    return true;
}

void tampilkanSemua(const vector<Buku>& data) {
    if (data.empty()) {
        cout << "Belum ada data buku tersimpan.\n";
        return;
    }

    
    cout << left << setw(10) << "Kode"
         << setw(38) << "Judul Buku"
         << right << setw(10) << "Stok" << "\n";
   

    for (const auto& b : data) {
        cout << left << setw(10) << b.kode
             << setw(38) << b.judul
             << right << setw(10) << b.stok << "\n";
    }

   
    cout << "Total jenis buku: " << data.size()
         << " | Total seluruh stok: " << hitungTotalStok(data) << "\n";
}

void cariBukuJudul(const vector<Buku>& data, const string& kataKunci) {
    if (data.empty()) {
        cout << "Data buku masih kosong.\n";
        return;
    }

    string kunciKecil = keHurufKecil(kataKunci);
    bool ditemukan = false;

    cout << "\nHasil pencarian untuk \"" << kataKunci << "\":\n";
    for (const auto& b : data) {
        if (keHurufKecil(b.judul).find(kunciKecil) != string::npos) {
            cout << "- [" << b.kode << "] " << b.judul
                 << " (Stok: " << b.stok << ")\n";
            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Data tidak ditemukan.\n";
    }
}

bool ubahStok(vector<Buku>& data, const string& kode, int stokBaru) {
    int idx = cariIndeksKode(data, kode);
    if (idx == -1) {
        return false;
    }
    data[idx].stok = stokBaru;
    return true;
}

bool hapusBuku(vector<Buku>& data, const string& kode) {
    int idx = cariIndeksKode(data, kode);
    if (idx == -1) {
        return false;
    }
    data.erase(data.begin() + idx);
    return true;
}

void urutkanBukuJudul(vector<Buku>& data) {
    sort(data.begin(), data.end(), [](const Buku& a, const Buku& b) {
        return keHurufKecil(a.judul) < keHurufKecil(b.judul);
    });
}

int hitungTotalStok(const vector<Buku>& data) {
    int total = 0;
    for (const auto& b : data) {
        total += b.stok;
    }
    return total;
}