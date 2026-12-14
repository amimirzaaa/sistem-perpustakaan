// model.h - struktur data, konstanta, dan fungsi bantu bersama
#pragma once
#include <string>
#include <vector>
#include <mutex>
#include "json.hpp"

const int LAMA_PINJAM = 7;       // hari
const int DENDA_PER_HARI = 1000; // rupiah
const int MAKS_PINJAM = 3;       // buku per anggota
const std::string FILE_DATA = "data.json";

struct Buku    { std::string kode, judul, penulis; int tahun = 0, stok = 0; };
struct Anggota { std::string id, nama, telp; };
struct Pinjam  { std::string id, kode; long tgl = 0, kembali = 0; int denda = 0; };
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Buku, kode, judul, penulis, tahun, stok)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Anggota, id, nama, telp)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Pinjam, id, kode, tgl, kembali, denda)

// Hasil sebuah operasi: berhasil atau tidak, beserta pesannya
struct Hasil { bool ok; std::string pesan; };

// Data bersama (didefinisikan di model.cpp)
extern std::vector<Buku> daftarBuku;
extern std::vector<Anggota> daftarAnggota;
extern std::vector<Pinjam> daftarPinjam;
extern std::mutex kunci;

long hariIni();
void simpan();
void muat();
std::string semuaData();
int cariBuku(const std::string &kode);
int cariAnggota(const std::string &id);
int pinjamAktif(const std::string &id);
bool bukuDipinjam(const std::string &kode);
