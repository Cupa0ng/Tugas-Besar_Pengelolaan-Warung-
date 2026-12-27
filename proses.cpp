#include <iostream>
#include "proses.h"
using namespace std;

void prosesPermintaanTerdepan(QueueAntrean &Q, adrBarang root, ListRelasi &LR, Tanggal hariIni, int &status) {
    PermintaanKeluar req;
    PermintaanKeluar keluar;
    bool ada;
    bool ok;
    peekAntrean(Q, req, ada);
    if (!ada) {
        status = 1;
    } else {
        adrBarang b = cariBarangByID(root, req.idBarang);
        if (b == NULL) {
            status = 2;
        } else if (req.jumlah > b->info.totalStok) {
            status = 3;
        } else if (req.jumlah > stokBelumKedaluwarsa(LR, b, hariIni)) {
            status = 4;
        } else {
            int sisa = req.jumlah;
            adrRelasi r = cariRelasiFEFO(LR, b, hariIni);
            while (sisa > 0 && r != NULL) {
                int ambil = sisa;
                if (r->jumlahStokDiLokasi < sisa) {
                    ambil = r->jumlahStokDiLokasi;
                }
                cout << "Ambil " << ambil << " dari " << r->ptrLokasi->info.kodeLokasi << " (exp ";
                tampilTanggal(r->tanggalKedaluwarsa);
                cout << ")\n";
                r->jumlahStokDiLokasi = r->jumlahStokDiLokasi - ambil;
                b->info.totalStok = b->info.totalStok - ambil;
                sisa = sisa - ambil;
                if (r->jumlahStokDiLokasi == 0) {
                    lepasRelasi(LR, r);
                }
                r = cariRelasiFEFO(LR, b, hariIni);
            }
            status = 0;
        }
        dequeue(Q, keluar, ok);
    }
}
