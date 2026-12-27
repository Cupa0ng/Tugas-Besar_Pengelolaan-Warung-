#include <iostream>
#include "antrean.h"
using namespace std;

void createQueue(QueueAntrean &Q) {
    Q.first = NULL;
    Q.last = NULL;
    Q.idBerikutnya = 1;
}

bool isEmptyQueue(QueueAntrean Q) {
    return Q.first == NULL;
}

adrAntrean alokasiAntrean(PermintaanKeluar x) {
    adrAntrean p = new ElmAntrean;
    p->info = x;
    p->prev = NULL;
    p->next = NULL;
    return p;
}

void enqueue(QueueAntrean &Q, adrAntrean p) {
    p->info.idPermintaan = Q.idBerikutnya;
    Q.idBerikutnya++;
    p->prev = NULL;
    p->next = NULL;
    if (Q.first == NULL) {
        Q.first = p;
        Q.last = p;
    } else {
        p->prev = Q.last;
        Q.last->next = p;
        Q.last = p;
    }
}

void enqueue(QueueAntrean &Q, int idBarang, int jumlah, int stokSaatIni, bool &berhasil) {
    berhasil = false;
    int sudahDipesan = totalPermintaanBarang(Q, idBarang);
    if (idBarang >= 1 && jumlah >= 1 && (sudahDipesan + jumlah) <= stokSaatIni) {
        PermintaanKeluar x;
        x.idPermintaan = 0;
        x.idBarang = idBarang;
        x.jumlah = jumlah;
        enqueue(Q, alokasiAntrean(x));
        berhasil = true;
    }
}

void dequeue(QueueAntrean &Q, PermintaanKeluar &hasil, bool &berhasil) {
    berhasil = false;
    if (Q.first != NULL) {
        hasil = Q.first->info;
        adrAntrean hapus = Q.first;
        Q.first = hapus->next;
        if (Q.first == NULL) {
            Q.last = NULL;
        } else {
            Q.first->prev = NULL;
        }
        hapus->next = NULL;
        hapus->prev = NULL;
        delete hapus;
        berhasil = true;
    }
}

void peekAntrean(QueueAntrean Q, PermintaanKeluar &hasil, bool &berhasil) {
    berhasil = false;
    if (Q.first != NULL) {
        hasil = Q.first->info;
        berhasil = true;
    }
}

int totalPermintaanBarang(QueueAntrean Q, int idBarang) {
    int total = 0;
    adrAntrean p = Q.first;
    while (p != NULL) {
        if (p->info.idBarang == idBarang) {
            total = total + p->info.jumlah;
        }
        p = p->next;
    }
    return total;
}

void batalkanPermintaan(QueueAntrean &Q, int idBarang, int &jumlahDibatalkan) {
    jumlahDibatalkan = 0;
    adrAntrean p = Q.first;
    while (p != NULL) {
        adrAntrean lanjut = p->next;
        if (p->info.idBarang == idBarang) {
            if (p == Q.first && p == Q.last) {
                Q.first = NULL;
                Q.last = NULL;
            } else if (p == Q.first) {
                Q.first = p->next;
                Q.first->prev = NULL;
            } else if (p == Q.last) {
                Q.last = p->prev;
                Q.last->next = NULL;
            } else {
                p->prev->next = p->next;
                p->next->prev = p->prev;
            }
            p->prev = NULL;
            p->next = NULL;
            delete p;
            jumlahDibatalkan++;
        }
        p = lanjut;
    }
}

int jumlahAntrean(QueueAntrean Q) {
    int jumlah = 0;
    adrAntrean p = Q.first;
    while (p != NULL) {
        jumlah++;
        p = p->next;
    }
    return jumlah;
}

void tampilAntrean(QueueAntrean Q) {
    adrAntrean p = Q.first;
    if (p == NULL) {
        cout << "Antrean kosong.\n";
    } else {
        while (p != NULL) {
            cout << "REQ-" << p->info.idPermintaan << " | ID Barang: " << p->info.idBarang
                 << " | Jumlah: " << p->info.jumlah << endl;
            p = p->next;
        }
    }
}
