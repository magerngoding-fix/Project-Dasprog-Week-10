# Project-Dasprog-Week-10
# Sistem Perpustakaan

Proyek praktikum pemrograman C++ terstruktur menggunakan pembagian file header (`.h`), source (`.cpp`), `Makefile`, dan penyimpanan permanen berbasis `fstream`.

## Fitur Utama
1. Tambah data buku (validasi kode unik)
2. Tampilkan seluruh daftar buku dan total stok
3. Cari buku berdasarkan kata kunci judul
4. Ubah stok buku berdasarkan kode
5. Hapus buku berdasarkan kode
6. Urutkan daftar buku berdasarkan judul (A–Z) menggunakan `std::sort`
7. Simpan dan muat data otomatis ke `data/buku.txt`

## Cara Kompilasi dan Menjalankan
```bash
# Menggunakan Makefile
make
./perpustakaan

# Atau kompilasi manual dengan g++
g++ -Wall -std=c++17 -Iinclude src/main.cpp src/buku.cpp -o perpustakaan
./perpustakaan
```