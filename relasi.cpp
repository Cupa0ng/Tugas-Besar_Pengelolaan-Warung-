#include <iostream>
#include "relasi.h"
using namespace std;

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

adrRelasi alokasiRelasi(adrBarang b, adrLokasi l, int jumlah, Tanggal masuk, Tanggal exp) {
    adrRelasi p = new ElmRelasi;
    p->ptrBarang = b;
    p->ptrLokasi = l;
    p->jumlahStokDiLokasi = jumlah;
    p->tanggalMasuk = masuk;
    p->tanggalKedaluwarsa = exp;
    p->next = NULL;
    return p;
}

void insertAfterRelasi(ListRelasi &L, adrRelasi p) {
    int idBaru = p->ptrBarang->info.idBarang;
    if (L.first == NULL || L.first->ptrBarang->info.idBarang > idBaru) {
        p->next = L.first;
        L.first = p;
    } else {
        adrRelasi prev = L.first;
        while (prev->next != NULL && prev->next->ptrBarang->info.idBarang <= idBaru) {
            prev = prev->next;
        }
        p->next = prev->next;
        prev->next = p;
    }
}

adrRelasi cariRelasi(ListRelasi L, adrBarang b, adrLokasi l) {
    adrRelasi p = L.first;
    while (p != NULL && !(p->ptrBarang == b && p->ptrLokasi == l)) {
        p = p->next;
    }
    return p;
}

int totalTerpakai(ListRelasi L, adrLokasi l) {
    int total = 0;
    adrRelasi p = L.first;
    while (p != NULL) {
        if (p->ptrLokasi == l) {
            total = total + p->jumlahStokDiLokasi;
        }
        p = p->next;
    }
    return total;
}

int sisaKapasitas(ListRelasi L, adrLokasi l) {
    return l->info.kapasitasMaksimal - totalTerpakai(L, l);
}

// tambah stok ke pasangan b-l (buat relasi baru kalau belum ada), tanpa cek kapasitas dan tanpa ubah totalStok
static void tambahRelasi(ListRelasi &L, adrBarang b, adrLokasi l, int jumlah, Tanggal masuk, Tanggal exp) {
    adrRelasi r = cariRelasi(L, b, l);
    if (r == NULL) {
        insertAfterRelasi(L, alokasiRelasi(b, l, jumlah, masuk, exp));
    } else {
        r->jumlahStokDiLokasi = r->jumlahStokDiLokasi + jumlah;
        if (bandingTanggal(masuk, r->tanggalMasuk) > 0) {
            r->tanggalMasuk = masuk;
        }
        if (bandingTanggal(exp, r->tanggalKedaluwarsa) < 0) {
            r->tanggalKedaluwarsa = exp;
        }
    }
}

void alokasikanStok(ListRelasi &L, adrBarang b, adrLokasi l, int jumlah, Tanggal masuk, Tanggal exp, int &status) {
    if (jumlah > sisaKapasitas(L, l)) {
        status = 2;
    } else {
        if (cariRelasi(L, b, l) == NULL) {
            status = 0;
        } else {
            status = 1;
        }
        tambahRelasi(L, b, l, jumlah, masuk, exp);
        b->info.totalStok = b->info.totalStok + jumlah;
    }
}

void lepasRelasi(ListRelasi &L, adrRelasi r) {
    if (L.first == r) {
        L.first = r->next;
    } else {
        adrRelasi prev = L.first;
        while (prev->next != r) {
            prev = prev->next;
        }
        prev->next = r->next;
    }
    delete r;
}

void hapusAlokasi(ListRelasi &L, adrBarang b, adrLokasi l, bool &berhasil) {
    adrRelasi r = cariRelasi(L, b, l);
    if (r == NULL) {
        berhasil = false;
    } else {
        b->info.totalStok = b->info.totalStok - r->jumlahStokDiLokasi;
        lepasRelasi(L, r);
        berhasil = true;
    }
}

void pindahStok(ListRelasi &L, adrBarang b, adrLokasi asal, adrLokasi tujuan, int jumlah, int &status) {
    adrRelasi r = cariRelasi(L, b, asal);
    if (asal == tujuan) {
        status = 1;
    } else if (r == NULL) {
        status = 2;
    } else if (jumlah > r->jumlahStokDiLokasi) {
        status = 3;
    } else if (jumlah > sisaKapasitas(L, tujuan)) {
        status = 4;
    } else {
        Tanggal masuk = r->tanggalMasuk;
        Tanggal exp = r->tanggalKedaluwarsa;
        r->jumlahStokDiLokasi = r->jumlahStokDiLokasi - jumlah;
        if (r->jumlahStokDiLokasi == 0) {
            lepasRelasi(L, r);
        }
        tambahRelasi(L, b, tujuan, jumlah, masuk, exp);
        status = 0;
    }
}

void hapusRelasiBarang(ListRelasi &L, adrBarang b) {
    adrRelasi prev = NULL;
    adrRelasi p = L.first;
    while (p != NULL) {
        adrRelasi berikut = p->next;
        if (p->ptrBarang == b) {
            if (prev == NULL) {
                L.first = berikut;
            } else {
                prev->next = berikut;
            }
            delete p;
        } else {
            prev = p;
        }
        p = berikut;
    }
}

void hapusRelasiLokasi(ListRelasi &L, adrLokasi l) {
    adrRelasi prev = NULL;
    adrRelasi p = L.first;
    while (p != NULL) {
        adrRelasi berikut = p->next;
        if (p->ptrLokasi == l) {
            p->ptrBarang->info.totalStok = p->ptrBarang->info.totalStok - p->jumlahStokDiLokasi;
            if (prev == NULL) {
                L.first = berikut;
            } else {
                prev->next = berikut;
            }
            delete p;
        } else {
            prev = p;
        }
        p = berikut;
    }
}

int stokBelumKedaluwarsa(ListRelasi L, adrBarang b, Tanggal hariIni) {
    int total = 0;
    adrRelasi p = L.first;
    while (p != NULL) {
        if (p->ptrBarang == b && bandingTanggal(p->tanggalKedaluwarsa, hariIni) >= 0) {
            total = total + p->jumlahStokDiLokasi;
        }
        p = p->next;
    }
    return total;
}

adrRelasi cariRelasiFEFO(ListRelasi L, adrBarang b, Tanggal hariIni) {
    adrRelasi hasil = NULL;
    adrRelasi p = L.first;
    while (p != NULL) {
        if (p->ptrBarang == b && p->jumlahStokDiLokasi > 0 &&
            bandingTanggal(p->tanggalKedaluwarsa, hariIni) >= 0) {
            if (hasil == NULL || bandingTanggal(p->tanggalKedaluwarsa, hasil->tanggalKedaluwarsa) < 0) {
                hasil = p;
            }
        }
        p = p->next;
    }
    return hasil;
}

void sesuaikanStok(ListRelasi &L, adrBarang b, adrLokasi l, int jumlahBaru, int &status) {
    adrRelasi r = cariRelasi(L, b, l);
    if (r == NULL) {
        status = 1;
    } else {
        int selisih = jumlahBaru - r->jumlahStokDiLokasi;
        if (selisih > sisaKapasitas(L, l)) {
            status = 2;
        } else {
            b->info.totalStok = b->info.totalStok + selisih;
            if (jumlahBaru == 0) {
                lepasRelasi(L, r);
            } else {
                r->jumlahStokDiLokasi = jumlahBaru;
            }
            status = 0;
        }
    }
}

void pantauPenyebaran(ListRelasi L, adrBarang b, int &jumlah) {
    adrRelasi p = L.first;
    while (p != NULL) {
        if (p->ptrBarang == b) {
            cout << p->ptrLokasi->info.kodeLokasi << " (" << p->ptrLokasi->info.jenisLokasi << ") | stok "
                 << p->jumlahStokDiLokasi << " | masuk ";
            tampilTanggal(p->tanggalMasuk);
            cout << " | exp ";
            tampilTanggal(p->tanggalKedaluwarsa);
            cout << endl;
            jumlah++;
        }
        p = p->next;
    }
}

void cekIsiRak(ListRelasi L, adrLokasi l, int &jumlah) {
    adrRelasi p = L.first;
    while (p != NULL) {
        if (p->ptrLokasi == l) {
            cout << p->ptrBarang->info.idBarang << " - " << p->ptrBarang->info.namaBarang
                 << " | stok " << p->jumlahStokDiLokasi << " | exp ";
            tampilTanggal(p->tanggalKedaluwarsa);
            cout << endl;
            jumlah++;
        }
        p = p->next;
    }
}

void tampilSemuaRelasi(ListRelasi L) {
    adrRelasi p = L.first;
    if (p == NULL) {
        cout << "Belum ada alokasi.\n";
    }
    while (p != NULL) {
        cout << p->ptrBarang->info.idBarang << " - " << p->ptrBarang->info.namaBarang
             << " @ " << p->ptrLokasi->info.kodeLokasi << " | stok " << p->jumlahStokDiLokasi
             << " | masuk ";
        tampilTanggal(p->tanggalMasuk);
        cout << " | exp ";
        tampilTanggal(p->tanggalKedaluwarsa);
        cout << endl;
        p = p->next;
    }
}

void tampilSisaKapasitas(ListLokasi LL, ListRelasi LR) {
    adrLokasi p = LL.first;
    if (p == NULL) {
        cout << "Belum ada lokasi.\n";
    }
    while (p != NULL) {
        int terpakai = totalTerpakai(LR, p);
        cout << p->info.kodeLokasi << " | kapasitas " << p->info.kapasitasMaksimal
             << " | terpakai " << terpakai
             << " | sisa " << p->info.kapasitasMaksimal - terpakai << endl;
        p = p->next;
    }
}
