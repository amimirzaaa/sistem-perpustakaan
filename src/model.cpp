// model.cpp - penyimpanan data (data.json) dan fungsi pencarian
#include <fstream>
#include <ctime>
#include "model.h"
using namespace std;
using json = nlohmann::json;

vector<Buku> daftarBuku;
vector<Anggota> daftarAnggota;
vector<Pinjam> daftarPinjam;
mutex kunci;  // cegah dua request mengubah data bersamaan

long hariIni() { return (long)(time(nullptr) / 86400); }

static json kumpulkan() {
    return {{"buku", daftarBuku}, {"anggota", daftarAnggota}, {"pinjam", daftarPinjam}};
}

void simpan() { ofstream(FILE_DATA) << kumpulkan().dump(2); }

void muat() {
    ifstream f(FILE_DATA);
    if (!f) return;  // pertama kali jalan: data kosong
    json j = json::parse(f, nullptr, false);
    if (j.is_discarded()) return;
    daftarBuku = j.value("buku", vector<Buku>{});
    daftarAnggota = j.value("anggota", vector<Anggota>{});
    daftarPinjam = j.value("pinjam", vector<Pinjam>{});
}

string semuaData() {
    lock_guard<mutex> g(kunci);
    return kumpulkan().dump();
}

int cariBuku(const string &kode) {
    for (size_t i = 0; i < daftarBuku.size(); i++)
        if (daftarBuku[i].kode == kode) return (int)i;
    return -1;
}

int cariAnggota(const string &id) {
    for (size_t i = 0; i < daftarAnggota.size(); i++)
        if (daftarAnggota[i].id == id) return (int)i;
    return -1;
}

int pinjamAktif(const string &id) {
    int n = 0;
    for (auto &p : daftarPinjam)
        if (p.id == id && p.kembali == 0) n++;
    return n;
}

bool bukuDipinjam(const string &kode) {
    for (auto &p : daftarPinjam)
        if (p.kode == kode && p.kembali == 0) return true;
    return false;
}
