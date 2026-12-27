#ifndef LAPORAN_H
#define LAPORAN_H

#include "barang.h"
#include "relasi.h"
#include "tanggal.h"

/* I.S. : root dan jumlah terdefinisi
   F.S. : Barang dengan totalStok < stokMinimum ditampilkan ke layar (urut ID), jumlah bertambah 1 tiap barang */
void laporanStokMenipis(adrBarang root, int &jumlah);

/* I.S. : LR, hariIni, batas, dan jumlah terdefinisi (batas >= hariIni)
   F.S. : Stok dengan tanggal kedaluwarsa <= batas ditampilkan terurut dari yang paling dekat
          (ditandai KEDALUWARSA jika < hariIni), jumlah berisi banyaknya baris yang tampil */
void laporanMendekatiKedaluwarsa(ListRelasi LR, Tanggal hariIni, Tanggal batas, int &jumlah);

/* I.S. : root terdefinisi
   F.S. : Mengembalikan total nilai aset seluruh stok (penjumlahan totalStok * hargaBeli pada BST) */
long long hitungNilaiStok(adrBarang root);

#endif
