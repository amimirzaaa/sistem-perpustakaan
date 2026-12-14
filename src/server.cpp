// server.cpp - titik masuk program: mendaftarkan endpoint API
#include <iostream>
#include "httplib.h"
#include "handlers.h"
using namespace std;
using json = nlohmann::json;

// Ubah Hasil menjadi balasan HTTP berisi JSON
static void balas(httplib::Response &res, const Hasil &h) {
    res.status = h.ok ? 200 : 400;
    res.set_content(json{{"ok", h.ok}, {"pesan", h.pesan}}.dump(), "application/json");
}

int main() {
    muat();
    httplib::Server svr;
    svr.set_mount_point("/", "./public");  // sajikan index.html, style.css, app.js

    svr.Get("/api/data", [](const httplib::Request &, httplib::Response &res) {
        res.set_content(semuaData(), "application/json");
    });
    svr.Post("/api/buku", [](const httplib::Request &req, httplib::Response &res) {
        balas(res, tambahBuku(req.body));
    });
    svr.Delete("/api/buku/:kode", [](const httplib::Request &req, httplib::Response &res) {
        balas(res, hapusBuku(req.path_params.at("kode")));
    });
    svr.Put("/api/buku/:kode", [](const httplib::Request &req, httplib::Response &res) {
        balas(res, ubahBuku(req.path_params.at("kode"), req.body));
    });
    svr.Post("/api/buku/:kode/stok", [](const httplib::Request &req, httplib::Response &res) {
        balas(res, ubahStok(req.path_params.at("kode"), req.body));
    });
    svr.Post("/api/anggota", [](const httplib::Request &req, httplib::Response &res) {
        balas(res, tambahAnggota(req.body));
    });
    svr.Delete("/api/anggota/:id", [](const httplib::Request &req, httplib::Response &res) {
        balas(res, hapusAnggota(req.path_params.at("id")));
    });
    svr.Post("/api/pinjam", [](const httplib::Request &req, httplib::Response &res) {
        balas(res, pinjamBuku(req.body));
    });
    svr.Post("/api/kembali", [](const httplib::Request &req, httplib::Response &res) {
        balas(res, kembalikanBuku(req.body));
    });

    // Body bukan JSON valid -> balas error rapi
    svr.set_exception_handler([](const httplib::Request &, httplib::Response &res, std::exception_ptr) {
        balas(res, {false, "Data yang dikirim tidak valid."});
    });

    cout << "Server berjalan di http://localhost:8080  (Ctrl+C untuk berhenti)\n";
    svr.listen("127.0.0.1", 8080);
    return 0;
}
