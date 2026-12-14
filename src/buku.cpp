// buku.cpp - fitur kelola buku
#include "handlers.h"
using namespace std;
using json = nlohmann::json;

Hasil tambahBuku(const string &body) {
    lock_guard<mutex> g(kunci);
    Buku b = json::parse(body).get<Buku>();
    if (b.kode.empty() || b.judul.empty()) return {false, "Kode dan judul wajib diisi."};
    if (cariBuku(b.kode) != -1) return {false, "Kode buku sudah dipakai."};
    if (b.stok < 0) return {false, "Stok tidak boleh negatif."};
    daftarBuku.push_back(b);
    simpan();
    return {true, "Buku ditambahkan."};
}

Hasil hapusBuku(const string &kode) {
    lock_guard<mutex> g(kunci);
    int i = cariBuku(kode);
    if (i == -1) return {false, "Buku tidak ditemukan."};
    if (bukuDipinjam(kode)) return {false, "Buku sedang dipinjam, tidak bisa dihapus."};
    daftarBuku.erase(daftarBuku.begin() + i);
    simpan();
    return {true, "Buku dihapus."};
}

// Edit judul, penulis, tahun, dan stok. Kode buku tidak boleh berubah.
Hasil ubahBuku(const string &kode, const string &body) {
    lock_guard<mutex> g(kunci);
    int i = cariBuku(kode);
    if (i == -1) return {false, "Buku tidak ditemukan."};
    Buku b = json::parse(body).get<Buku>();
    if (b.judul.empty()) return {false, "Judul wajib diisi."};
    if (b.stok < 0) return {false, "Stok tidak boleh negatif."};
    daftarBuku[i].judul = b.judul;
    daftarBuku[i].penulis = b.penulis;
    daftarBuku[i].tahun = b.tahun;
    daftarBuku[i].stok = b.stok;
    simpan();
    return {true, "Data buku diperbarui."};
}

// Tambah (jumlah > 0) atau kurangi (jumlah < 0) stok
Hasil ubahStok(const string &kode, const string &body) {
    lock_guard<mutex> g(kunci);
    int i = cariBuku(kode);
    if (i == -1) return {false, "Buku tidak ditemukan."};
    int jumlah = json::parse(body).value("jumlah", 0);
    if (jumlah == 0) return {false, "Jumlah tidak valid."};
    if (daftarBuku[i].stok + jumlah < 0) return {false, "Stok tidak cukup untuk dikurangi."};
    daftarBuku[i].stok += jumlah;
    simpan();
    return {true, jumlah > 0 ? "Stok ditambah " + to_string(jumlah) + "."
                             : "Stok dikurangi " + to_string(-jumlah) + "."};
}
