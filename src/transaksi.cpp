// transaksi.cpp - peminjaman, pengembalian, dan perhitungan denda
#include "handlers.h"
using namespace std;
using json = nlohmann::json;

Hasil pinjamBuku(const string &body) {
    lock_guard<mutex> g(kunci);
    json j = json::parse(body);
    string id = j.value("id", ""), kode = j.value("kode", "");
    int ib = cariBuku(kode);
    if (cariAnggota(id) == -1) return {false, "Anggota tidak ditemukan."};
    if (ib == -1) return {false, "Buku tidak ditemukan."};
    if (daftarBuku[ib].stok <= 0) return {false, "Stok buku habis."};
    if (pinjamAktif(id) >= MAKS_PINJAM)
        return {false, "Batas pinjam " + to_string(MAKS_PINJAM) + " buku tercapai."};
    daftarBuku[ib].stok--;
    Pinjam p;
    p.id = id;
    p.kode = kode;
    p.tgl = hariIni();
    daftarPinjam.push_back(p);
    simpan();
    return {true, "Peminjaman dicatat."};
}

Hasil kembalikanBuku(const string &body) {
    lock_guard<mutex> g(kunci);
    int idx = json::parse(body).value("index", -1);
    if (idx < 0 || idx >= (int)daftarPinjam.size()) return {false, "Data tidak ditemukan."};
    Pinjam &p = daftarPinjam[idx];
    if (p.kembali != 0) return {false, "Buku sudah dikembalikan."};
    p.kembali = hariIni();
    long telat = (p.kembali - p.tgl) - LAMA_PINJAM;
    p.denda = (telat > 0) ? (int)telat * DENDA_PER_HARI : 0;
    int ib = cariBuku(p.kode);
    if (ib != -1) daftarBuku[ib].stok++;
    simpan();
    if (p.denda > 0) return {true, "Dikembalikan. Denda Rp" + to_string(p.denda) + "."};
    return {true, "Dikembalikan tepat waktu."};
}
