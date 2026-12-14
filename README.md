# Sistem Perpustakaan

Aplikasi manajemen perpustakaan berbasis web. Backend ditulis dengan **C++** (REST API), tampilan dengan **HTML, CSS, dan JavaScript**.
Final project mata kuliah Pemrograman, Universitas AMIKOM Yogyakarta.

## Anggota Kelompok

| Nama | NIM | Bagian |
|---|---|---|
| (isi nama) | (isi NIM) | Manajemen buku |
| (isi nama) | (isi NIM) | Manajemen anggota & penyimpanan |
| (isi nama) | (isi NIM) | Peminjaman, pengembalian, denda |
| (isi nama) | (isi NIM) | Tampilan (HTML & CSS) |
| (isi nama) | (isi NIM) | Logika frontend (JavaScript) & dokumentasi |

## Fitur

- Kelola buku: tambah, edit, tambah/kurangi stok, hapus, cari berdasarkan judul atau penulis
- Kelola anggota: daftar dan hapus
- Peminjaman maksimal 3 buku per anggota selama 7 hari
- Pengembalian dengan denda otomatis Rp1.000 per hari keterlambatan
- Dashboard ringkasan: statistik, pinjaman yang perlu perhatian, ketersediaan buku
- Data tersimpan di `data.json`

## Struktur Project

```
.
├── Makefile
├── src/
│   ├── model.h / model.cpp   struktur data, simpan & muat data.json, fungsi pencarian
│   ├── handlers.h            daftar fungsi logika
│   ├── buku.cpp              fitur buku
│   ├── anggota.cpp           fitur anggota
│   ├── transaksi.cpp         pinjam, kembali, denda
│   └── server.cpp            main() dan daftar endpoint API
├── public/
│   ├── index.html            kerangka halaman
│   ├── style.css             tampilan
│   └── app.js                logika frontend (fetch ke API)
└── lib/                      library (diunduh lewat make deps, tidak masuk git)
```

## Cara Menjalankan (Linux / Pop!_OS / Ubuntu)

```bash
sudo apt install build-essential git curl   # sekali saja
git clone <url-repository>
cd <nama-folder>
make deps    # unduh library, sekali saja
make run     # kompilasi dan jalankan server
```
Buka **http://localhost:8080** di browser. Hentikan server dengan `Ctrl+C`.

## API

| Method | Alamat | Fungsi |
|---|---|---|
| GET | `/api/data` | Ambil semua data |
| POST | `/api/buku` | Tambah buku |
| PUT | `/api/buku/:kode` | Edit judul, penulis, tahun, stok |
| POST | `/api/buku/:kode/stok` | Tambah/kurangi stok (`{"jumlah": 5}`) |
| DELETE | `/api/buku/:kode` | Hapus buku |
| POST | `/api/anggota` | Daftarkan anggota |
| DELETE | `/api/anggota/:id` | Hapus anggota |
| POST | `/api/pinjam` | Catat peminjaman |
| POST | `/api/kembali` | Catat pengembalian |

Setiap aksi dibalas dengan `{"ok": true/false, "pesan": "..."}`.

## Konsep C++ yang Digunakan

Variable dan tipe data (`int`, `long`, `string`, `bool`), `struct`, `vector`, percabangan (`if`), perulangan (`for`), fungsi yang dipisah per file, file I/O (`data.json`), `mutex`, serta library `cpp-httplib` dan `nlohmann/json`.

## Alur Kerja Git

1. `git pull` sebelum mulai bekerja
2. Buat branch per fitur: `git checkout -b fitur-nama`
3. Commit kecil dengan pesan jelas, lalu `git push -u origin fitur-nama`
4. Buka Pull Request di GitHub, di-review anggota lain, lalu merge ke `main`
