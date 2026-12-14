// handlers.h - daftar fungsi logika bisnis (tanpa urusan HTTP)
#pragma once
#include "model.h"

Hasil tambahBuku(const std::string &body);       // buku.cpp
Hasil hapusBuku(const std::string &kode);        // buku.cpp
Hasil ubahBuku(const std::string &kode, const std::string &body);  // buku.cpp
Hasil ubahStok(const std::string &kode, const std::string &body);  // buku.cpp
Hasil tambahAnggota(const std::string &body);    // anggota.cpp
Hasil hapusAnggota(const std::string &id);       // anggota.cpp
Hasil pinjamBuku(const std::string &body);       // transaksi.cpp
Hasil kembalikanBuku(const std::string &body);   // transaksi.cpp
