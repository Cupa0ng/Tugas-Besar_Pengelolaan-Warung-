#include <iostream>
#include <string>
#include "barang.h"
#include "lokasi.h"
#include "tanggal.h"
#include "relasi.h"
#include "antrean.h"
#include "proses.h"
#include "laporan.h"
using namespace std;

// baca angka, ulangi kalau yang diketik bukan angka
int bacaInt(string label) {
    int x = 0;
    bool ok = false;
    while (!ok) {
        cout << label;
        cin >> x;
        if (cin.eof()) {
            x = 0;
            ok = true;
        } else if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Harus angka!\n";
        } else {
            cin.ignore(1000, '\n');
            ok = true;
        }
    }
    return x;
}

// baca teks, ulangi kalau kosong
string bacaString(string label) {
    string s = "";
    while (s == "" && !cin.eof()) {
        cout << label;
        getline(cin, s);
    }
    return s;
}

// baca tanggal (hari, bulan, tahun), ulangi sampai tanggalnya valid
Tanggal bacaTanggal(string label) {
    Tanggal t;
    bool ok = false;
    cout << label << endl;
    while (!ok) {
        t.hari = bacaInt("  Hari  : ");
        t.bulan = bacaInt("  Bulan : ");
        t.tahun = bacaInt("  Tahun : ");
        if (isTanggalValid(t) || cin.eof()) {
            ok = true;
        } else {
            cout << "Tanggal tidak valid, ulangi.\n";
        }
    }
    return t;
}

// minta ID barang lalu cari, NULL kalau tidak ketemu
adrBarang pilihBarang(adrBarang root) {
    adrBarang b = cariBarangByID(root, bacaInt("ID barang: "));
    if (b == NULL) {
        cout << "Barang tidak ditemukan.\n";
    }
    return b;
}

// minta kode lokasi lalu cari, NULL kalau tidak ketemu
adrLokasi pilihLokasi(ListLokasi L, string label) {
    adrLokasi l = cariLokasi(L, bacaString(label));
    if (l == NULL) {
        cout << "Lokasi tidak ditemukan.\n";
    }
    return l;
}

// beri peringatan kalau permintaan yang antre sudah melebihi stok barang
void cekAntreanKelebihan(QueueAntrean Q, adrBarang b) {
    int antre = totalPermintaanBarang(Q, b->info.idBarang);
    if (antre > b->info.totalStok) {
        cout << "Peringatan: permintaan antre untuk barang ini (" << antre
             << ") melebihi stok sekarang (" << b->info.totalStok
             << "), sebagian bisa dibatalkan saat diproses.\n";
    }
}

Barang inputBarang(int id) {
    Barang b;
    b.idBarang = id;
    b.namaBarang = bacaString("Nama barang: ");
    b.kategori = bacaString("Kategori: ");
    b.satuan = bacaString("Satuan: ");
    b.hargaBeli = bacaInt("Harga beli: ");
    b.hargaJual = bacaInt("Harga jual: ");
    b.stokMinimum = bacaInt("Stok min: ");
    b.totalStok = 0;
    return b;
}

void menuBarang(adrBarang &root, ListRelasi &LR, QueueAntrean &Q) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\nMENU BARANG\n";
        cout << "1. Tambah Barang\n";
        cout << "2. Cari Barang by ID\n";
        cout << "3. Cari Barang by Nama\n";
        cout << "4. Edit Barang\n";
        cout << "5. Hapus Barang\n";
        cout << "6. Tampil Semua Barang (Inorder)\n";
        cout << "7. Tampil Preorder\n";
        cout << "8. Tampil Postorder\n";
        cout << "9. Jumlah Node & Tinggi Pohon\n";
        cout << "0. Kembali\n";
        pilih = bacaInt("Pilih: ");

        if (pilih == 1) {
            int id = bacaInt("ID barang: ");
            if (id <= 0) {
                cout << "ID harus lebih dari 0!\n";
            } else if (cariBarangByID(root, id) != NULL) {
                cout << "ID sudah ada!\n";
            } else {
                bool ok;
                Barang b = inputBarang(id);
                if (b.hargaBeli < 0 || b.hargaJual < 0 || b.stokMinimum < 0) {
                    cout << "Harga dan stok tidak boleh negatif, data dibatalkan.\n";
                } else {
                    insertBarang(root, alokasiBarang(b), ok);
                    cout << "Berhasil ditambahkan. Stok awal 0, isi lewat menu Alokasi Stok.\n";
                }
            }
        } else if (pilih == 2) {
            adrBarang p = cariBarangByID(root, bacaInt("ID yang dicari: "));
            if (p != NULL) tampilDetailBarang(p);
            else cout << "Barang tidak ditemukan.\n";
        } else if (pilih == 3) {
            int jumlah = 0;
            cariBarangByNama(root, bacaString("Nama yang dicari: "), jumlah);
            if (jumlah == 0) cout << "Tidak ada yang cocok.\n";
        } else if (pilih == 4) {
            adrBarang p = cariBarangByID(root, bacaInt("ID yang diedit: "));
            if (p != NULL) {
                Barang b = inputBarang(p->info.idBarang);
                if (b.hargaBeli < 0 || b.hargaJual < 0 || b.stokMinimum < 0) {
                    cout << "Harga dan stok tidak boleh negatif, edit dibatalkan.\n";
                } else {
                    ubahBarang(p, b);
                    cout << "Barang diperbarui.\n";
                }
            } else {
                cout << "Barang tidak ditemukan.\n";
            }
        } else if (pilih == 5) {
            adrBarang p = cariBarangByID(root, bacaInt("ID yang dihapus: "));
            if (p != NULL) {
                bool ok;
                int batal;
                batalkanPermintaan(Q, p->info.idBarang, batal);   // permintaan barang ini ikut dibatalkan
                hapusRelasiBarang(LR, p);   // relasi dihapus dulu supaya tidak ada pointer menggantung
                deleteBarang(root, p->info.idBarang, ok);
                cout << "Terhapus (beserta alokasinya, " << batal << " permintaan antrean dibatalkan)\n";
            } else {
                cout << "Gagal hapus, ID tidak ada\n";
            }
        } else if (pilih == 6) {
            if (root == NULL) cout << "Belum ada barang.\n";
            else tampilInorder(root);
        } else if (pilih == 7) {
            tampilPreorder(root);
        } else if (pilih == 8) {
            tampilPostorder(root);
        } else if (pilih == 9) {
            cout << "Jumlah node : " << hitungNode(root) << endl;
            cout << "Tinggi pohon: " << tinggiPohon(root) << endl;
        } else if (pilih != 0) {
            cout << "Pilihan tidak ada.\n";
        }
    }
}

void menuLokasi(ListLokasi &L, ListRelasi &LR) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\nMENU LOKASI\n";
        cout << "1. Tambah Lokasi\n";
        cout << "2. Edit Lokasi\n";
        cout << "3. Hapus Lokasi\n";
        cout << "4. Tampil Lokasi\n";
        cout << "5. Tampil Sisa Kapasitas\n";
        cout << "0. Kembali\n";
        pilih = bacaInt("Pilih: ");

        if (pilih == 1) {
            Lokasi x;
            x.kodeLokasi = bacaString("Kode lokasi: ");
            if (cariLokasi(L, x.kodeLokasi) != NULL) {
                cout << "Kode sudah ada!\n";
            } else {
                x.jenisLokasi = bacaString("Jenis lokasi: ");
                x.kapasitasMaksimal = bacaInt("Kapasitas: ");
                if (x.kapasitasMaksimal <= 0) {
                    cout << "Kapasitas harus lebih dari 0, data dibatalkan.\n";
                } else {
                    insertFirstLokasi(L, alokasiLokasi(x));
                    cout << "Lokasi disisipkan.\n";
                }
            }
        } else if (pilih == 2) {
            adrLokasi p = cariLokasi(L, bacaString("Kode yang diedit: "));
            if (p != NULL) {
                string jenis = bacaString("Jenis baru: ");
                int kap = bacaInt("Kapasitas baru: ");
                if (kap <= 0) {
                    cout << "Kapasitas harus lebih dari 0, edit dibatalkan.\n";
                } else if (kap < totalTerpakai(LR, p)) {
                    cout << "Kapasitas baru lebih kecil dari stok yang sudah ada ("
                         << totalTerpakai(LR, p) << "), edit dibatalkan.\n";
                } else {
                    ubahLokasi(p, jenis, kap);
                    cout << "Lokasi diperbarui.\n";
                }
            } else {
                cout << "Lokasi tidak ditemukan.\n";
            }
        } else if (pilih == 3) {
            adrLokasi p = cariLokasi(L, bacaString("Kode yang dihapus: "));
            if (p != NULL) {
                bool ok;
                string kode = p->info.kodeLokasi;
                hapusRelasiLokasi(LR, p);   // relasi dihapus dulu, totalStok barang ikut dikurangi
                deleteLokasi(L, kode, ok);
                cout << "Lokasi dihapus (beserta alokasinya).\n";
            } else {
                cout << "Lokasi tidak ditemukan.\n";
            }
        } else if (pilih == 4) {
            tampilLokasi(L);
        } else if (pilih == 5) {
            tampilSisaKapasitas(L, LR);
        } else if (pilih != 0) {
            cout << "Pilihan tidak ada.\n";
        }
    }
}

void menuAlokasi(adrBarang root, ListLokasi LL, ListRelasi &LR, QueueAntrean Q) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\nMENU ALOKASI STOK\n";
        cout << "1. Alokasikan Stok ke Lokasi\n";
        cout << "2. Hapus Alokasi\n";
        cout << "3. Pindahkan Stok Antar Lokasi\n";
        cout << "4. Pantau Penyebaran Produk\n";
        cout << "5. Cek Isi Rak\n";
        cout << "6. Tampil Semua Alokasi\n";
        cout << "7. Sesuaikan Stok (Koreksi Jumlah)\n";
        cout << "0. Kembali\n";
        pilih = bacaInt("Pilih: ");

        if (pilih == 1) {
            adrBarang b = pilihBarang(root);
            adrLokasi l = NULL;
            if (b != NULL) l = pilihLokasi(LL, "Kode lokasi: ");
            if (b != NULL && l != NULL) {
                int jumlah = bacaInt("Jumlah stok: ");
                if (jumlah <= 0) {
                    cout << "Jumlah harus lebih dari 0.\n";
                } else {
                    Tanggal masuk = bacaTanggal("Tanggal masuk:");
                    Tanggal exp = bacaTanggal("Tanggal kedaluwarsa:");
                    if (bandingTanggal(exp, masuk) < 0) {
                        cout << "Tanggal kedaluwarsa tidak boleh sebelum tanggal masuk.\n";
                    } else {
                        int status;
                        alokasikanStok(LR, b, l, jumlah, masuk, exp, status);
                        if (status == 0) cout << "Alokasi baru berhasil.\n";
                        else if (status == 1) cout << "Stok ditambahkan ke alokasi yang sudah ada.\n";
                        else cout << "Gagal, sisa kapasitas lokasi hanya " << sisaKapasitas(LR, l) << ".\n";
                    }
                }
            }
        } else if (pilih == 2) {
            adrBarang b = pilihBarang(root);
            adrLokasi l = NULL;
            if (b != NULL) l = pilihLokasi(LL, "Kode lokasi: ");
            if (b != NULL && l != NULL) {
                bool ok;
                hapusAlokasi(LR, b, l, ok);
                if (ok) {
                    cout << "Alokasi dihapus.\n";
                    cekAntreanKelebihan(Q, b);
                } else {
                    cout << "Barang tidak dialokasikan di lokasi itu.\n";
                }
            }
        } else if (pilih == 3) {
            adrBarang b = pilihBarang(root);
            adrLokasi asal = NULL;
            adrLokasi tujuan = NULL;
            if (b != NULL) asal = pilihLokasi(LL, "Kode lokasi asal: ");
            if (asal != NULL) tujuan = pilihLokasi(LL, "Kode lokasi tujuan: ");
            if (b != NULL && asal != NULL && tujuan != NULL) {
                int jumlah = bacaInt("Jumlah dipindah: ");
                if (jumlah <= 0) {
                    cout << "Jumlah harus lebih dari 0.\n";
                } else {
                    int status;
                    pindahStok(LR, b, asal, tujuan, jumlah, status);
                    if (status == 0) cout << "Stok berhasil dipindah.\n";
                    else if (status == 1) cout << "Lokasi asal dan tujuan sama.\n";
                    else if (status == 2) cout << "Barang tidak ada di lokasi asal.\n";
                    else if (status == 3) cout << "Stok di lokasi asal tidak cukup.\n";
                    else cout << "Gagal, sisa kapasitas tujuan hanya " << sisaKapasitas(LR, tujuan) << ".\n";
                }
            }
        } else if (pilih == 4) {
            adrBarang b = pilihBarang(root);
            if (b != NULL) {
                int jumlah = 0;
                cout << b->info.namaBarang << " (total stok " << b->info.totalStok << ")\n";
                pantauPenyebaran(LR, b, jumlah);
                if (jumlah == 0) cout << "Barang ini belum dialokasikan ke lokasi mana pun.\n";
            }
        } else if (pilih == 5) {
            adrLokasi l = pilihLokasi(LL, "Kode lokasi: ");
            if (l != NULL) {
                int jumlah = 0;
                cekIsiRak(LR, l, jumlah);
                if (jumlah == 0) cout << "Lokasi ini masih kosong.\n";
                cout << "Sisa kapasitas: " << sisaKapasitas(LR, l) << endl;
            }
        } else if (pilih == 6) {
            tampilSemuaRelasi(LR);
        } else if (pilih == 7) {
            adrBarang b = pilihBarang(root);
            adrLokasi l = NULL;
            if (b != NULL) l = pilihLokasi(LL, "Kode lokasi: ");
            if (b != NULL && l != NULL) {
                adrRelasi r = cariRelasi(LR, b, l);
                if (r == NULL) {
                    cout << "Barang tidak dialokasikan di lokasi itu.\n";
                } else {
                    cout << "Stok tercatat sekarang: " << r->jumlahStokDiLokasi << endl;
                    int baru = bacaInt("Jumlah stok yang benar (0 = habis/dihapus): ");
                    if (baru < 0) {
                        cout << "Jumlah tidak boleh negatif.\n";
                    } else {
                        int status;
                        sesuaikanStok(LR, b, l, baru, status);
                        if (status == 0) {
                            cout << "Stok disesuaikan. Total stok barang sekarang " << b->info.totalStok << ".\n";
                            cekAntreanKelebihan(Q, b);
                        } else {
                            cout << "Gagal, sisa kapasitas lokasi tidak cukup untuk penambahan itu.\n";
                        }
                    }
                }
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak ada.\n";
        }
    }
}

void menuAntrean(QueueAntrean &Q, adrBarang root, ListRelasi &LR) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\nMENU ANTREAN PERMINTAAN KELUAR\n";
        cout << "1. Ajukan Permintaan\n";
        cout << "2. Proses Permintaan Terdepan (FEFO)\n";
        cout << "3. Tampil Antrean\n";
        cout << "0. Kembali\n";
        pilih = bacaInt("Pilih: ");

        if (pilih == 1) {
            adrBarang b = pilihBarang(root);
            if (b != NULL) {
                int tersedia = b->info.totalStok - totalPermintaanBarang(Q, b->info.idBarang);
                cout << "Stok tersedia (stok dikurangi yang sudah antre): " << tersedia << endl;
                int jumlah = bacaInt("Jumlah diminta: ");
                if (jumlah <= 0) {
                    cout << "Jumlah harus lebih dari 0.\n";
                } else {
                    bool ok;
                    enqueue(Q, b->info.idBarang, jumlah, b->info.totalStok, ok);
                    if (ok) cout << "Permintaan masuk antrean sebagai REQ-" << Q.idBerikutnya - 1 << ".\n";
                    else cout << "Gagal, melebihi stok yang tersedia.\n";
                }
            }
        } else if (pilih == 2) {
            if (isEmptyQueue(Q)) {
                cout << "Antrean kosong.\n";
            } else {
                Tanggal hariIni = bacaTanggal("Tanggal hari ini:");
                int status;
                prosesPermintaanTerdepan(Q, root, LR, hariIni, status);
                if (status == 0) cout << "Permintaan selesai diproses.\n";
                else if (status == 2) cout << "Permintaan dibatalkan, barangnya tidak ditemukan.\n";
                else if (status == 3) cout << "Permintaan dibatalkan, stok tidak cukup.\n";
                else cout << "Permintaan dibatalkan, stok yang belum kedaluwarsa tidak cukup.\n"
                          << "Stok kedaluwarsa tidak diambil, buang lewat Menu Alokasi > Sesuaikan Stok.\n";
            }
        } else if (pilih == 3) {
            tampilAntrean(Q);
            cout << "Jumlah permintaan menunggu: " << jumlahAntrean(Q) << endl;
        } else if (pilih != 0) {
            cout << "Pilihan tidak ada.\n";
        }
    }
}

void menuLaporan(adrBarang root, ListRelasi LR) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\nMENU LAPORAN\n";
        cout << "1. Daftar Stok Menipis\n";
        cout << "2. Daftar Mendekati Kedaluwarsa\n";
        cout << "3. Total Nilai Stok\n";
        cout << "0. Kembali\n";
        pilih = bacaInt("Pilih: ");

        if (pilih == 1) {
            int jumlah = 0;
            laporanStokMenipis(root, jumlah);
            if (jumlah == 0) cout << "Tidak ada barang yang stoknya menipis.\n";
        } else if (pilih == 2) {
            Tanggal hariIni = bacaTanggal("Tanggal hari ini:");
            int hari = bacaInt("Tampilkan yang kedaluwarsa dalam berapa hari ke depan: ");
            if (hari < 0) {
                cout << "Jumlah hari tidak boleh negatif.\n";
            } else {
                int jumlah = 0;
                Tanggal batas = tambahHari(hariIni, hari);
                cout << "Batas pemeriksaan: ";
                tampilTanggal(batas);
                cout << endl;
                laporanMendekatiKedaluwarsa(LR, hariIni, batas, jumlah);
                if (jumlah == 0) cout << "Tidak ada stok yang mendekati kedaluwarsa.\n";
            }
        } else if (pilih == 3) {
            cout << "Total nilai stok (stok x harga beli): Rp " << hitungNilaiStok(root) << endl;
        } else if (pilih != 0) {
            cout << "Pilihan tidak ada.\n";
        }
    }
}

int main() {
    adrBarang root;
    ListLokasi lokasi;
    ListRelasi relasi;
    QueueAntrean antrean;
    createTree(root);
    createListLokasi(lokasi);
    createListRelasi(relasi);
    createQueue(antrean);

    int pilih = 0;
    do {
        cout << "\n=== APLIKASI WARUNG ===\n";
        cout << "1. Menu Barang\n";
        cout << "2. Menu Lokasi\n";
        cout << "3. Menu Alokasi Stok\n";
        cout << "4. Menu Antrean Permintaan\n";
        cout << "5. Menu Laporan\n";
        cout << "0. Exit\n";
        pilih = bacaInt("Pilihan: ");

        if (pilih == 1) {
            menuBarang(root, relasi, antrean);
        } else if (pilih == 2) {
            menuLokasi(lokasi, relasi);
        } else if (pilih == 3) {
            menuAlokasi(root, lokasi, relasi, antrean);
        } else if (pilih == 4) {
            menuAntrean(antrean, root, relasi);
        } else if (pilih == 5) {
            menuLaporan(root, relasi);
        } else if (pilih != 0) {
            cout << "Pilihan tidak ada.\n";
        }
    } while (pilih != 0);

    cout << "Program selesai.\n";
    return 0;
}
