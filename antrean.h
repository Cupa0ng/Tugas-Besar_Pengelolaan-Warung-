#ifndef ANTREAN_H
#define ANTREAN_H

// Queue permintaan keluar, memakai Doubly Linked List
struct PermintaanKeluar {
    int idPermintaan;   // diisi otomatis saat enqueue
    int idBarang;
    int jumlah;
};

typedef struct ElmAntrean *adrAntrean;
struct ElmAntrean {
    PermintaanKeluar info;
    adrAntrean prev;
    adrAntrean next;
};

struct QueueAntrean {
    adrAntrean first;
    adrAntrean last;
    int idBerikutnya;   // penghitung ID permintaan (auto-increment)
};

/* I.S. : Q sembarang
   F.S. : Terbentuk queue kosong, Q.first = NULL, Q.last = NULL, idBerikutnya = 1 */
void createQueue(QueueAntrean &Q);

/* I.S. : Q terdefinisi
   F.S. : Mengembalikan true jika Q kosong (Q.first == NULL), false jika tidak */
bool isEmptyQueue(QueueAntrean Q);

/* I.S. : x terdefinisi
   F.S. : Mengembalikan alamat elemen antrean baru dengan info = x, prev = NULL, next = NULL */
adrAntrean alokasiAntrean(PermintaanKeluar x);

/* I.S. : Q terdefinisi (mungkin kosong), p terdefinisi dan tidak NULL
   F.S. : p ditambahkan sebagai elemen terakhir Q (insert last), idPermintaan p diisi
          dari Q.idBerikutnya, lalu Q.idBerikutnya bertambah 1 */
void enqueue(QueueAntrean &Q, adrAntrean p);

/* I.S. : Q, idBarang, jumlah, dan stokSaatIni terdefinisi
   F.S. : Jika idBarang >= 1, jumlah >= 1, dan total permintaan barang itu di Q + jumlah <= stokSaatIni,
          permintaan baru ditambahkan di belakang Q dan berhasil = true; jika tidak, Q tetap dan berhasil = false */
void enqueue(QueueAntrean &Q, int idBarang, int jumlah, int stokSaatIni, bool &berhasil);

/* I.S. : Q terdefinisi
   F.S. : Jika Q tidak kosong, info elemen terdepan disimpan ke hasil, elemen dihapus dan didealokasi,
          berhasil = true; jika Q kosong, Q tetap dan berhasil = false */
void dequeue(QueueAntrean &Q, PermintaanKeluar &hasil, bool &berhasil);

/* I.S. : Q terdefinisi
   F.S. : Jika Q tidak kosong, info elemen terdepan disalin ke hasil tanpa menghapus elemen dan berhasil = true;
          jika Q kosong, berhasil = false */
void peekAntrean(QueueAntrean Q, PermintaanKeluar &hasil, bool &berhasil);

/* I.S. : Q dan idBarang terdefinisi
   F.S. : Mengembalikan total jumlah permintaan untuk idBarang yang sedang menunggu di Q */
int totalPermintaanBarang(QueueAntrean Q, int idBarang);

/* I.S. : Q dan idBarang terdefinisi
   F.S. : Seluruh permintaan pada Q dengan info.idBarang == idBarang dihapus dan didealokasi;
          jumlahDibatalkan berisi banyaknya permintaan yang dihapus */
void batalkanPermintaan(QueueAntrean &Q, int idBarang, int &jumlahDibatalkan);

/* I.S. : Q terdefinisi
   F.S. : Mengembalikan banyaknya elemen permintaan di dalam Q */
int jumlahAntrean(QueueAntrean Q);

/* I.S. : Q terdefinisi
   F.S. : Menampilkan seluruh isi antrean dari terdepan hingga terakhir ke layar */
void tampilAntrean(QueueAntrean Q);

#endif
