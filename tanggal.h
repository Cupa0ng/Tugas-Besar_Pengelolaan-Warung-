#ifndef TANGGAL_H
#define TANGGAL_H

struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

/* I.S. : tahun terdefinisi
   F.S. : Mengembalikan true jika tahun adalah tahun kabisat (366 hari), false jika bukan */
bool isKabisat(int tahun);

/* I.S. : bulan dan tahun terdefinisi
   F.S. : Mengembalikan jumlah hari maksimal pada bulan dan tahun tersebut (0 jika bulan tidak valid) */
int jumlahHariDalamBulan(int bulan, int tahun);

/* I.S. : t terdefinisi
   F.S. : Mengembalikan true jika tanggal t valid sesuai kalender, false jika tidak */
bool isTanggalValid(Tanggal t);

/* I.S. : t1 dan t2 terdefinisi dan valid
   F.S. : Mengembalikan -1 jika t1 lebih dulu dari t2, 0 jika sama, 1 jika t1 lebih akhir dari t2 */
int bandingTanggal(Tanggal t1, Tanggal t2);

/* I.S. : t terdefinisi dan valid
   F.S. : Menampilkan tanggal t ke layar dengan format DD/MM/YYYY */
void tampilTanggal(Tanggal t);

/* I.S. : t terdefinisi dan valid, n >= 0
   F.S. : Mengembalikan tanggal baru hasil penambahan n hari dari tanggal t */
Tanggal tambahHari(Tanggal t, int n);

#endif
