#ifndef PROSES_H
#define PROSES_H

#include "barang.h"
#include "relasi.h"
#include "antrean.h"
#include "tanggal.h"

// I.S. Q, root, LR terdefinisi, hariIni valid
// F.S. permintaan terdepan diproses dan dikeluarkan dari antrean. Stok diambil dari
//      lokasi dengan tanggal kedaluwarsa terdekat lebih dulu (FEFO). Stok yang sudah
//      kedaluwarsa pada hariIni tidak diambil. totalStok dikurangi sesuai jumlah diambil.
// status: 0 = berhasil, 1 = antrean kosong,
//         2 = dibatalkan (barang tidak ditemukan), 3 = dibatalkan (stok tidak cukup),
//         4 = dibatalkan (stok yang belum kedaluwarsa tidak cukup)
void prosesPermintaanTerdepan(QueueAntrean &Q, adrBarang root, ListRelasi &LR, Tanggal hariIni, int &status);

#endif
