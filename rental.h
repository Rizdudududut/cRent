#ifndef RENTAL_H
#define RENTAL_H

#include <stddef.h>

#define FILE_KENDARAAN "kendaraan.csv"
#define FILE_PENYEWAAN "penyewaan.csv"
#define HEADER_KENDARAAN "KodeKendaraan,Merk,Jenis,Tahun,HargaPerHari,Stok"
#define HEADER_PENYEWAAN "IDSewa,KodeKendaraan,NamaPenyewa,LamaSewa,TotalBayar,Status,Denda"

#define MAKS_KENDARAAN 200
#define MAKS_PENYEWAAN 1000
#define PANJANG_BARIS 512
#define UKURAN_INPUT 128

#define KODE_UKURAN 10
#define MERK_UKURAN 30
#define JENIS_UKURAN 20
#define NAMA_UKURAN 40

#define TAHUN_MIN 1990
#define TAHUN_MAKS 2026
#define HARGA_MIN 50000
#define HARGA_MAKS 5000000
#define STOK_MAKS 999
#define LAMA_MAKS 365
#define NILAI_MAKS 2000000000
#define STOK_MENIPIS 2
#define PERSEN_DENDA 50

typedef struct {
    char kode[KODE_UKURAN];
    char merk[MERK_UKURAN];
    char jenis[JENIS_UKURAN];
    int tahun;
    int harga;
    int stok;
} Kendaraan;

typedef struct {
    char id[KODE_UKURAN];
    char kode[KODE_UKURAN];
    char nama[NAMA_UKURAN];
    int lama;
    int total;
    int status;
    int denda;
} Penyewaan;

typedef struct {
    Kendaraan kendaraan[MAKS_KENDARAAN];
    int nKendaraan;
    Penyewaan penyewaan[MAKS_PENYEWAAN];
    int nPenyewaan;
    int berubah;
} Sistem;

int bacaKendaraan(const char *namaFile, Kendaraan data[], int maks);
int simpanKendaraan(const char *namaFile, const Kendaraan data[], int n);
int bacaPenyewaan(const char *namaFile, Penyewaan data[], int maks, const Kendaraan kendaraan[], int nKendaraan);
int simpanPenyewaan(const char *namaFile, const Penyewaan data[], int n);
void muatData(Sistem *s);
int simpanSemua(Sistem *s);

void hapusAkhirBaris(char *teks);
void potongSpasi(char *teks);
void keHurufBesar(char *teks);
int salinTeks(char *tujuan, size_t ukuran, const char *sumber);
int teksValid(const char *teks);
int kodeValid(const char *teks);
int parseAngka(const char *teks, int minimal, int maksimal, int *hasil);
int pecahBaris(char *baris, char *kolom[], int maksKolom);
int bacaAngka(const char *pesan, int minimal, int maksimal, int *hasil);
int bacaTeks(const char *pesan, char *hasil, size_t ukuran);
int bacaKode(const char *pesan, char *hasil, size_t ukuran);
int bacaYaTidak(const char *pesan);
void tampilKendaraan(const Kendaraan data[], int n);
void tampilPenyewaan(const Penyewaan data[], int n);
int tambahKendaraan(Kendaraan data[], int *n, int maks);
int sewaKendaraan(Kendaraan kendaraan[], int nKendaraan, Penyewaan sewa[], int *nSewa, int maks);
void menuTampil(const Sistem *s);
void menuTambah(Sistem *s);

int cariSequential(const Kendaraan data[], int n, const char *kunci, int *jumlahBanding);
int cariBinary(const Kendaraan data[], int n, const char *kunci, int *jumlahBanding);
int indeksKendaraan(const Kendaraan data[], int n, const char *kode);
int indeksPenyewaan(const Penyewaan data[], int n, const char *id);
void tukar(Kendaraan *a, Kendaraan *b);
void urutKode(Kendaraan data[], int n);
void urutHarga(Kendaraan data[], int n);
int terurutKode(const Kendaraan data[], int n);
void menuCari(Sistem *s);
void menuUrut(Sistem *s);

int hitungBiaya(int harga, int lama);
int hitungDenda(int harga, int lamaSewa, int lamaAktual);
char statusStok(int stok);
const char *labelStatus(char status);
long long totalPendapatan(const Penyewaan data[], int n);
long long pendapatanKendaraan(const Penyewaan data[], int n, const char *kode);
int jumlahSewa(const Penyewaan data[], int n, const char *kode);
int jumlahAktif(const Penyewaan data[], int n, const char *kode);
int indeksTerlaris(const Kendaraan kendaraan[], int nKendaraan, const Penyewaan sewa[], int nSewa);
int kembalikanKendaraan(Kendaraan kendaraan[], int nKendaraan, Penyewaan sewa[], int nSewa);
void rekapPendapatan(const Kendaraan kendaraan[], int nKendaraan, const Penyewaan sewa[], int nSewa);
void laporanStok(const Kendaraan kendaraan[], int nKendaraan, const Penyewaan sewa[], int nSewa);
void menuFiturKhusus(Sistem *s);

#endif
