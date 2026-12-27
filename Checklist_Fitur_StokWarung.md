# Checklist Fitur StokWarung

Keterangan: `[x]` sudah jadi dan sudah diuji, `[ ]` belum.
Rencana: 30% (barang dan lokasi), 85% (alokasi, tanggal, antrean FEFO), 100% (laporan dan penyelesaian akhir).

**Status saat ini: 100% selesai (semua fitur sudah jadi dan diuji)**

---

## 1. Barang (BST), Tahap 1

| Status | Fitur | Keterangan |
|---|---|---|
| [x] | Tambah barang | Tolak ID ganda dan ID < 1 |
| [x] | Cari barang berdasarkan ID | Pencarian BST |
| [x] | Cari barang berdasarkan nama | Sequential (traversal), cocok sebagian kata |
| [x] | Edit barang | `idBarang` dan `totalStok` tidak ikut berubah |
| [x] | Hapus barang (node BST) | 3 kasus: daun, satu anak, dua anak |
| [x] | Hapus barang beserta relasinya | Relasi dihapus dulu, baru node BST |
| [x] | Tampil inorder (semua barang, urut ID) | |
| [x] | Tampil preorder | |
| [x] | Tampil postorder | |
| [x] | Hitung jumlah node | |
| [x] | Hitung tinggi pohon | |

## 2. Lokasi (SLL), Tahap 1

| Status | Fitur | Keterangan |
|---|---|---|
| [x] | Tambah lokasi | Insert first, tolak kode ganda dan kapasitas < 1 |
| [x] | Edit lokasi | Jenis dan kapasitas |
| [x] | Hapus lokasi (elemen list) | Awal, tengah, akhir |
| [x] | Hapus lokasi beserta relasinya | totalStok barang ikut dikurangi |
| [x] | Tampil semua lokasi | |
| [x] | Tampil sisa kapasitas | Kapasitas, terpakai, sisa |

## 3. Alokasi Stok (MLL-02), Tahap 2

| Status | Fitur |
|---|---|
| [x] | Struktur List Relasi (`relasi.h/.cpp`) |
| [x] | Alokasikan stok (insert after, terurut ID_Barang) |
| [x] | Alokasi ulang pada pasangan yang sama (stok bertambah, tanggal kedaluwarsa terdekat) |
| [x] | Hapus alokasi |
| [x] | Pindahkan stok antar lokasi |
| [x] | Pantau penyebaran produk |
| [x] | Cek isi rak |
| [x] | Pembaruan `totalStok` otomatis |
| [x] | Cek kapasitas maksimal lokasi |
| [x] | Validasi dan perbandingan tanggal (`tanggal.h/.cpp`) |

## 4. Laporan, Tahap 3

| Status | Fitur |
|---|---|
| [x] | Daftar stok menipis (Total_Stok < Stok_Minimum) |
| [x] | Daftar mendekati kedaluwarsa (urut terdekat) |
| [x] | Total nilai stok (stok x Harga_Beli) |

## 5. Antrean (Queue DLL), Tahap 3

| Status | Fitur |
|---|---|
| [x] | Struktur Queue (`antrean.h/.cpp`) |
| [x] | Ajukan permintaan keluar (enqueue, tolak jika melebihi stok) |
| [x] | Proses permintaan terdepan dengan FEFO (dequeue) |
| [x] | Tampil antrean |
| [x] | Batalkan permintaan jika barang sudah dihapus |

## 6. Aturan Integritas Data (proposal 2.4.7)

| Status | Aturan | Tahap |
|---|---|---|
| [x] | Total_Stok selalu diperbarui (alokasi, hapus alokasi, antrean) | 2 dan 3 |
| [x] | Total stok di satu lokasi tidak melebihi kapasitas | 2 |
| [x] | Satu pasangan Barang-Lokasi hanya satu relasi | 2 |
| [x] | Hapus barang atau lokasi menghapus relasinya dulu | 2 |
| [x] | Permintaan keluar tidak melebihi stok | 3 |
| [x] | Queue menyimpan ID sebagai nilai, bukan pointer | 3 |

## 7. Aturan Penulisan Mata Kuliah

| Status | Aturan |
|---|---|
| [x] | Tanpa variabel global (Tahap 1) |
| [x] | Tanpa `break` / `return` di dalam perulangan (Tahap 1) |
| [x] | ADT dipisah ke file `.h` dan `.cpp` (Tahap 1) |
| [x] | Spesifikasi I.S./F.S. pada ADT Barang dan Lokasi |
| [x] | I.S./F.S. pada ADT Relasi, Antrean, dan Proses |
| [x] | Insert first dipakai pada SLL Lokasi |
| [x] | Insert after dipakai pada List Relasi |
| [x] | Insert last (enqueue) dipakai pada Queue |

## 8. Daftar File

| Status | File | Tahap |
|---|---|---|
| [x] | `barang.h`, `barang.cpp` | 1 |
| [x] | `lokasi.h`, `lokasi.cpp` | 1 |
| [x] | `main.cpp` (menu Barang, Lokasi, Alokasi, Antrean) | menu Barang, Lokasi, Alokasi, Antrean, Laporan |
| [x] | `tanggal.h`, `tanggal.cpp` | 2 |
| [x] | `relasi.h`, `relasi.cpp` | 2 |
| [x] | `antrean.h`, `antrean.cpp` | 3 |
| [x] | `proses.h`, `proses.cpp` (FEFO: BST + Relasi + Queue) | 3 |
| [x] | `laporan.h`, `laporan.cpp` | 100% |

---

## Ringkasan Progres

| Kelompok | Selesai | Total |
|---|---|---|
| Barang (BST) | 11 | 11 |
| Lokasi (SLL) | 6 | 6 |
| Alokasi (MLL-02) | 10 | 10 |
| Laporan | 3 | 3 |
| Antrean (Queue) | 5 | 5 |

Semua fitur selesai. Catatan: laporan mendekati kedaluwarsa meminta tanggal hari ini dan jumlah hari ke depan; modul `tanggal` ditambah fungsi `tambahHari`.
