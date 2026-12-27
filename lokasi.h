#ifndef LOKASI_H
#define LOKASI_H

#include <string>
using namespace std;

struct Lokasi {
    string kodeLokasi, jenisLokasi;
    int kapasitasMaksimal;
};

typedef struct ElmLokasi *adrLokasi;
struct ElmLokasi {
    Lokasi info;
    adrLokasi next;
};

struct ListLokasi {
    adrLokasi first;
};

/* I.S. : L sembarang
   F.S. : Terbentuk list lokasi kosong dengan L.first = NULL */
void createListLokasi(ListLokasi &L);

/* I.S. : x terdefinisi
   F.S. : Mengembalikan alamat elemen lokasi baru berisi info = x dan next = NULL */
adrLokasi alokasiLokasi(Lokasi x);

/* I.S. : L terdefinisi (mungkin kosong), p terdefinisi dan tidak NULL
   F.S. : p ditambahkan sebagai elemen pertama pada list L (insert first) */
void insertFirstLokasi(ListLokasi &L, adrLokasi p);

/* I.S. : L dan kode terdefinisi
   F.S. : Mengembalikan alamat elemen dengan kodeLokasi == kode, atau NULL jika tidak ditemukan */
adrLokasi cariLokasi(ListLokasi L, string kode);

/* I.S. : p terdefinisi dan tidak NULL, jenisBaru dan kapasitasBaru terdefinisi
   F.S. : jenisLokasi dan kapasitasMaksimal pada elemen p diperbarui dengan nilai baru */
void ubahLokasi(adrLokasi p, string jenisBaru, int kapasitasBaru);

/* I.S. : L dan kode terdefinisi
   F.S. : Elemen dengan kodeLokasi == kode dihapus dan didealokasi dari L serta berhasil = true;
          jika tidak ditemukan, L tetap dan berhasil = false */
void deleteLokasi(ListLokasi &L, string kode, bool &berhasil);

/* I.S. : L terdefinisi
   F.S. : Seluruh data lokasi pada list L ditampilkan ke layar */
void tampilLokasi(ListLokasi L);

#endif
