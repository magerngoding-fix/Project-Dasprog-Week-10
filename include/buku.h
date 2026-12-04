// include/buku.h
#ifndef BUKU_H
#define BUKU_H

#include <string>
#include <vector>

struct Buku {
    std::string kode;
    std::string judul;
    int stok;
};

// Prototipe fungsi pengelolaan file (fstream)
void muatData(std::vector<Buku>& data, const std::string& namaFile);
void simpanData(const std::vector<Buku>& data, const std::string& namaFile);

// Prototipe fungsi fitur utama
int cariIndeksKode(const std::vector<Buku>& data, const std::string& kode);
bool tambahBuku(std::vector<Buku>& data, const Buku& b);
void tampilkanSemua(const std::vector<Buku>& data);
void cariBukuJudul(const std::vector<Buku>& data, const std::string& kataKunci);
bool ubahStok(std::vector<Buku>& data, const std::string& kode, int stokBaru);
bool hapusBuku(std::vector<Buku>& data, const std::string& kode);
void urutkanBukuJudul(std::vector<Buku>& data);
int hitungTotalStok(const std::vector<Buku>& data);

#endif