#ifndef RELASI_H
#define RELASI_H

#include "barang.h"
#include "lokasi.h"
#include "tanggal.h"

// List Relasi (MLL-02): menghubungkan Barang (BST) dan Lokasi (SLL), N to M
typedef struct ElmRelasi *adrRelasi;
struct ElmRelasi {
    adrBarang ptrBarang;
    adrLokasi ptrLokasi;
    int jumlahStokDiLokasi;
    Tanggal tanggalMasuk, tanggalKedaluwarsa;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

/* I.S. : L sembarang
   F.S. : Terbentuk list relasi kosong dengan L.first = NULL */
void createListRelasi(ListRelasi &L);

/* I.S. : b, l, jumlah, masuk, dan exp terdefinisi
   F.S. : Mengembalikan alamat elemen relasi baru dengan data terisi dan next = NULL */
adrRelasi alokasiRelasi(adrBarang b, adrLokasi l, int jumlah, Tanggal masuk, Tanggal exp);

/* I.S. : L terdefinisi (mungkin kosong), p terdefinisi dan tidak NULL
   F.S. : p disisipkan setelah elemen terakhir yang ID barangnya <= ID barang p (insert after, terurut idBarang) */
void insertAfterRelasi(ListRelasi &L, adrRelasi p);

/* I.S. : L, b, dan l terdefinisi
   F.S. : Mengembalikan alamat elemen relasi pasangan barang b dan lokasi l, atau NULL jika belum ada */
adrRelasi cariRelasi(ListRelasi L, adrBarang b, adrLokasi l);

/* I.S. : L dan l terdefinisi
   F.S. : Mengembalikan total unit semua barang yang tersimpan di lokasi l */
int totalTerpakai(ListRelasi L, adrLokasi l);

/* I.S. : L dan l terdefinisi
   F.S. : Mengembalikan sisa kapasitas lokasi l (kapasitasMaksimal dikurangi totalTerpakai) */
int sisaKapasitas(ListRelasi L, adrLokasi l);

/* I.S. : L, b, l, jumlah, masuk, dan exp terdefinisi
   F.S. : Jika kapasitas cukup, stok ditambahkan ke pasangan b-l (tanggalMasuk diambil terbaru,
          tanggalKedaluwarsa diambil terdekat) dan totalStok b bertambah.
          status: 0 = relasi baru, 1 = ditambah ke relasi lama, 2 = gagal (kapasitas tidak cukup) */
void alokasikanStok(ListRelasi &L, adrBarang b, adrLokasi l, int jumlah, Tanggal masuk, Tanggal exp, int &status);

/* I.S. : L, b, dan l terdefinisi
   F.S. : Jika relasi pasangan b-l ada, relasi dihapus, totalStok b dikurangi, dan berhasil = true;
          jika tidak ada, L tetap dan berhasil = false */
void hapusAlokasi(ListRelasi &L, adrBarang b, adrLokasi l, bool &berhasil);

/* I.S. : L, b, asal, tujuan, dan jumlah terdefinisi
   F.S. : Stok barang b dipindahkan dari lokasi asal ke lokasi tujuan tanpa mengubah totalStok.
          status: 0 = berhasil, 1 = asal sama dengan tujuan, 2 = relasi asal tidak ada,
                  3 = stok asal kurang, 4 = kapasitas tujuan tidak cukup */
void pindahStok(ListRelasi &L, adrBarang b, adrLokasi asal, adrLokasi tujuan, int jumlah, int &status);

/* I.S. : L dan b terdefinisi
   F.S. : Seluruh elemen relasi yang menunjuk ke barang b dihapus dan didealokasi dari L */
void hapusRelasiBarang(ListRelasi &L, adrBarang b);

/* I.S. : L dan l terdefinisi
   F.S. : Seluruh elemen relasi yang menunjuk ke lokasi l dihapus dan didealokasi, serta totalStok barang terkait dikurangi */
void hapusRelasiLokasi(ListRelasi &L, adrLokasi l);

/* I.S. : L terdefinisi, r ada di dalam L
   F.S. : Elemen r dicopot dari list L dan didealokasi (totalStok barang tidak diubah) */
void lepasRelasi(ListRelasi &L, adrRelasi r);

/* I.S. : L, b, dan hariIni terdefinisi
   F.S. : Mengembalikan total stok barang b yang tanggal kedaluwarsanya >= hariIni (belum kedaluwarsa) */
int stokBelumKedaluwarsa(ListRelasi L, adrBarang b, Tanggal hariIni);

/* I.S. : L, b, dan hariIni terdefinisi
   F.S. : Mengembalikan alamat relasi barang b dengan tanggal kedaluwarsa terdekat (FEFO) yang belum kedaluwarsa,
          atau NULL jika tidak ada */
adrRelasi cariRelasiFEFO(ListRelasi L, adrBarang b, Tanggal hariIni);

/* I.S. : L, b, l terdefinisi, jumlahBaru >= 0
   F.S. : Stok pasangan b-l diubah menjadi jumlahBaru (dihapus jika 0) dan totalStok b disesuaikan.
          status: 0 = berhasil, 1 = relasi tidak ada, 2 = kapasitas lokasi tidak cukup */
void sesuaikanStok(ListRelasi &L, adrBarang b, adrLokasi l, int jumlahBaru, int &status);

/* I.S. : L dan b terdefinisi
   F.S. : Seluruh lokasi tempat barang b dialokasikan ditampilkan ke layar, jumlah berisi banyaknya lokasi */
void pantauPenyebaran(ListRelasi L, adrBarang b, int &jumlah);

/* I.S. : L dan l terdefinisi
   F.S. : Seluruh barang yang tersimpan di lokasi l ditampilkan ke layar, jumlah berisi banyaknya jenis barang */
void cekIsiRak(ListRelasi L, adrLokasi l, int &jumlah);

/* I.S. : L terdefinisi
   F.S. : Seluruh elemen relasi pada list L ditampilkan ke layar sesuai urutan list */
void tampilSemuaRelasi(ListRelasi L);

/* I.S. : LL dan LR terdefinisi
   F.S. : Kapasitas maksimal, terpakai, dan sisa kapasitas setiap lokasi ditampilkan ke layar */
void tampilSisaKapasitas(ListLokasi LL, ListRelasi LR);

#endif
