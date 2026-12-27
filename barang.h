#ifndef BARANG_H
#define BARANG_H

#include <string>
using namespace std;

struct Barang {
    int idBarang;
    string namaBarang, kategori, satuan;
    int hargaBeli, hargaJual, stokMinimum, totalStok;
};

typedef struct NodeBarang *adrBarang;
struct NodeBarang {
    Barang info;
    adrBarang left, right;
};

/* I.S. : root sembarang
   F.S. : Terbentuk pohon BST kosong dengan root = NULL */
void createTree(adrBarang &root);

/* I.S. : x terdefinisi
   F.S. : Mengembalikan alamat node baru berisi info = x, left = NULL, dan right = NULL */
adrBarang alokasiBarang(Barang x);

/* I.S. : root terdefinisi (mungkin kosong), p terdefinisi dan tidak NULL
   F.S. : p masuk ke dalam BST sesuai urutan idBarang dan berhasil = true;
          jika idBarang sudah ada, pohon tetap dan berhasil = false */
void insertBarang(adrBarang &root, adrBarang p, bool &berhasil);

/* I.S. : root dan id terdefinisi
   F.S. : Mengembalikan alamat node dengan idBarang == id, atau NULL jika tidak ditemukan */
adrBarang cariBarangByID(adrBarang root, int id);

/* I.S. : root, kata, dan jumlah terdefinisi
   F.S. : Barang yang namanya memuat substring kata ditampilkan ke layar, jumlah bertambah 1 setiap ketemu */
void cariBarangByNama(adrBarang root, string kata, int &jumlah);

/* I.S. : p terdefinisi dan tidak NULL, baru terdefinisi
   F.S. : Data info pada p diperbarui sesuai baru, kecuali idBarang dan totalStok tetap */
void ubahBarang(adrBarang p, Barang baru);

/* I.S. : root dan id terdefinisi
   F.S. : Node dengan idBarang == id dihapus dan didealokasi dari BST serta berhasil = true;
          jika tidak ditemukan, BST tetap dan berhasil = false */
void deleteBarang(adrBarang &root, int id, bool &berhasil);

/* I.S. : p terdefinisi dan tidak NULL
   F.S. : Data ringkas barang pada node p ditampilkan ke layar */
void tampilBarang(adrBarang p);

/* I.S. : p terdefinisi dan tidak NULL
   F.S. : Seluruh rincian atribut barang pada node p ditampilkan ke layar */
void tampilDetailBarang(adrBarang p);

/* I.S. : root terdefinisi
   F.S. : Seluruh node barang pada BST ditampilkan secara terurut naik (Inorder) */
void tampilInorder(adrBarang root);

/* I.S. : root terdefinisi
   F.S. : Seluruh node barang pada BST ditampilkan secara Preorder */
void tampilPreorder(adrBarang root);

/* I.S. : root terdefinisi
   F.S. : Seluruh node barang pada BST ditampilkan secara Postorder */
void tampilPostorder(adrBarang root);

/* I.S. : root terdefinisi
   F.S. : Mengembalikan banyaknya node barang yang ada di dalam BST */
int hitungNode(adrBarang root);

/* I.S. : root terdefinisi
   F.S. : Mengembalikan tinggi pohon BST (0 jika kosong) */
int tinggiPohon(adrBarang root);

#endif
