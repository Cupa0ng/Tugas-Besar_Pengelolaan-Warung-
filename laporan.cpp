#include <iostream>
#include "laporan.h"
using namespace std;

void laporanStokMenipis(adrBarang root, int &jumlah) {
    if (root != NULL) {
        laporanStokMenipis(root->left, jumlah);
        if (root->info.totalStok < root->info.stokMinimum) {
            cout << root->info.idBarang << " - " << root->info.namaBarang
                 << " | stok " << root->info.totalStok
                 << " | minimum " << root->info.stokMinimum
                 << " | kurang " << root->info.stokMinimum - root->info.totalStok << endl;
            jumlah++;
        }
        laporanStokMenipis(root->right, jumlah);
    }
}

// list sementara untuk mengurutkan relasi berdasarkan tanggal kedaluwarsa
typedef struct ElmUrut *adrUrut;
struct ElmUrut {
    adrRelasi rel;
    adrUrut next;
};

static void sisipUrut(adrUrut &first, adrRelasi r) {
    adrUrut p = new ElmUrut;
    p->rel = r;
    p->next = NULL;
    if (first == NULL || bandingTanggal(r->tanggalKedaluwarsa, first->rel->tanggalKedaluwarsa) < 0) {
        p->next = first;
        first = p;
    } else {
        adrUrut prev = first;
        while (prev->next != NULL &&
               bandingTanggal(prev->next->rel->tanggalKedaluwarsa, r->tanggalKedaluwarsa) <= 0) {
            prev = prev->next;
        }
        p->next = prev->next;
        prev->next = p;
    }
}

void laporanMendekatiKedaluwarsa(ListRelasi LR, Tanggal hariIni, Tanggal batas, int &jumlah) {
    adrUrut urut = NULL;
    adrRelasi r = LR.first;
    while (r != NULL) {
        if (r->jumlahStokDiLokasi > 0 && bandingTanggal(r->tanggalKedaluwarsa, batas) <= 0) {
            sisipUrut(urut, r);
        }
        r = r->next;
    }

    while (urut != NULL) {
        adrUrut hapus = urut;
        adrRelasi x = hapus->rel;
        tampilTanggal(x->tanggalKedaluwarsa);
        cout << " | " << x->ptrBarang->info.idBarang << " - " << x->ptrBarang->info.namaBarang
             << " | " << x->ptrLokasi->info.kodeLokasi
             << " | stok " << x->jumlahStokDiLokasi;
        if (bandingTanggal(x->tanggalKedaluwarsa, hariIni) < 0) {
            cout << " | KEDALUWARSA";
        }
        cout << endl;
        jumlah++;
        urut = urut->next;
        delete hapus;
    }
}

long long hitungNilaiStok(adrBarang root) {
    long long total = 0;
    if (root != NULL) {
        total = (long long) root->info.totalStok * root->info.hargaBeli;
        total = total + hitungNilaiStok(root->left) + hitungNilaiStok(root->right);
    }
    return total;
}
