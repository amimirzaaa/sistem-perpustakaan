// anggota.cpp - fitur kelola anggota
#include "handlers.h"
using namespace std;
using json = nlohmann::json;

Hasil tambahAnggota(const string &body) {
    lock_guard<mutex> g(kunci);
    Anggota a = json::parse(body).get<Anggota>();
    if (a.id.empty() || a.nama.empty()) return {false, "ID dan nama wajib diisi."};
    if (cariAnggota(a.id) != -1) return {false, "ID anggota sudah dipakai."};
    daftarAnggota.push_back(a);
    simpan();
    return {true, "Anggota didaftarkan."};
}

Hasil hapusAnggota(const string &id) {
    lock_guard<mutex> g(kunci);
    int i = cariAnggota(id);
    if (i == -1) return {false, "Anggota tidak ditemukan."};
    if (pinjamAktif(id) > 0) return {false, "Anggota masih punya pinjaman."};
    daftarAnggota.erase(daftarAnggota.begin() + i);
    simpan();
    return {true, "Anggota dihapus."};
}
