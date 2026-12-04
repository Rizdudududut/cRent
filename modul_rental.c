#include <stdio.h>
#include <string.h>
#include "rental.h"

int hitungBiaya(int harga, int lama)
{
    return harga * lama;
}

int hitungDenda(int harga, int lamaSewa, int lamaAktual)
{
    if (lamaAktual <= lamaSewa) {
        return 0;
    }
    return (lamaAktual - lamaSewa) * (harga * PERSEN_DENDA / 100);
}

char statusStok(int stok)
{
    if (stok <= 0) {
        return 'H';
    }
    if (stok <= STOK_MENIPIS) {
        return 'M';
    }
    return 'T';
}

const char *labelStatus(char status)
{
    switch (status) {
    case 'H':
        return "Habis";
    case 'M':
        return "Menipis";
    default:
        return "Tersedia";
    }
}

long long totalPendapatan(const Penyewaan data[], int n)
{
    long long total = 0;
    int i;

    if (data == NULL) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        total += data[i].total;
        total += data[i].denda;
    }
    return total;
}

long long pendapatanKendaraan(const Penyewaan data[], int n, const char *kode)
{
    long long total = 0;
    int i;

    if (data == NULL || kode == NULL) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (strcmp(data[i].kode, kode) == 0) {
            total += data[i].total;
            total += data[i].denda;
        }
    }
    return total;
}

int jumlahSewa(const Penyewaan data[], int n, const char *kode)
{
    int jumlah = 0;
    int i;

    if (data == NULL || kode == NULL) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (strcmp(data[i].kode, kode) == 0) {
            jumlah++;
        }
    }
    return jumlah;
}

int jumlahAktif(const Penyewaan data[], int n, const char *kode)
{
    int jumlah = 0;
    int i;

    if (data == NULL || kode == NULL) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (strcmp(data[i].kode, kode) == 0 && data[i].status == 0) {
            jumlah++;
        }
    }
    return jumlah;
}

int indeksTerlaris(const Kendaraan kendaraan[], int nKendaraan, const Penyewaan sewa[], int nSewa)
{
    int terbaik = -1;
    int maksimum = 0;
    int jumlah;
    int i;

    if (kendaraan == NULL || sewa == NULL) {
        return -1;
    }
    for (i = 0; i < nKendaraan; i++) {
        jumlah = jumlahSewa(sewa, nSewa, kendaraan[i].kode);
        if (jumlah > maksimum) {
            maksimum = jumlah;
            terbaik = i;
        }
    }
    return terbaik;
}

int kembalikanKendaraan(Kendaraan kendaraan[], int nKendaraan, Penyewaan sewa[], int nSewa)
{
    char id[KODE_UKURAN];
    int indeksSewa;
    int indeksKend;
    int lamaAktual;
    int denda;

    if (kendaraan == NULL || sewa == NULL) {
        return 0;
    }
    if (nSewa == 0) {
        puts("Belum ada data penyewaan.");
        return 0;
    }
    if (!bacaKode("ID penyewaan: ", id, sizeof id)) {
        return 0;
    }
    indeksSewa = indeksPenyewaan(sewa, nSewa, id);
    if (indeksSewa < 0) {
        printf("ID penyewaan %s tidak ditemukan.\n", id);
        return 0;
    }
    if (sewa[indeksSewa].status == 1) {
        puts("Kendaraan pada penyewaan ini sudah dikembalikan.");
        return 0;
    }
    indeksKend = indeksKendaraan(kendaraan, nKendaraan, sewa[indeksSewa].kode);
    if (indeksKend < 0) {
        puts("Data kendaraan untuk penyewaan ini tidak ditemukan.");
        return 0;
    }
    printf("Lama sewa yang disepakati: %d hari\n", sewa[indeksSewa].lama);
    if (!bacaAngka("Lama pemakaian sebenarnya (hari): ", 1, LAMA_MAKS, &lamaAktual)) {
        return 0;
    }
    denda = hitungDenda(kendaraan[indeksKend].harga, sewa[indeksSewa].lama, lamaAktual);
    sewa[indeksSewa].status = 1;
    sewa[indeksSewa].denda = denda;
    kendaraan[indeksKend].stok++;
    if (denda > 0) {
        printf("Terlambat %d hari. Denda: Rp%d (total bayar Rp%d)\n", lamaAktual - sewa[indeksSewa].lama,
               denda, sewa[indeksSewa].total + denda);
    } else {
        puts("Dikembalikan tepat waktu. Tidak ada denda.");
    }
    return 1;
}

void rekapPendapatan(const Kendaraan kendaraan[], int nKendaraan, const Penyewaan sewa[], int nSewa)
{
    int i;

    if (kendaraan == NULL || sewa == NULL) {
        return;
    }
    if (nKendaraan == 0) {
        puts("Belum ada data kendaraan.");
        return;
    }
    printf("\n%-9s %-20s %12s %16s\n", "Kode", "Merk", "Jml Sewa", "Pendapatan");
    printf("--------------------------------------------------------------\n");
    for (i = 0; i < nKendaraan; i++) {
        printf("%-9s %-20s %12d %16lld\n", kendaraan[i].kode, kendaraan[i].merk,
               jumlahSewa(sewa, nSewa, kendaraan[i].kode),
               pendapatanKendaraan(sewa, nSewa, kendaraan[i].kode));
    }
    printf("--------------------------------------------------------------\n");
    printf("%-9s %-20s %12d %16lld\n", "TOTAL", "", nSewa, totalPendapatan(sewa, nSewa));
}

void laporanStok(const Kendaraan kendaraan[], int nKendaraan, const Penyewaan sewa[], int nSewa)
{
    int aktif;
    int i;

    if (kendaraan == NULL || sewa == NULL) {
        return;
    }
    if (nKendaraan == 0) {
        puts("Belum ada data kendaraan.");
        return;
    }
    printf("\n%-9s %-20s %9s %8s %7s  %-9s\n", "Kode", "Merk", "Tersedia", "Disewa", "Total", "Status");
    printf("--------------------------------------------------------------------\n");
    for (i = 0; i < nKendaraan; i++) {
        aktif = jumlahAktif(sewa, nSewa, kendaraan[i].kode);
        printf("%-9s %-20s %9d %8d %7d  %-9s\n", kendaraan[i].kode, kendaraan[i].merk,
               kendaraan[i].stok, aktif, kendaraan[i].stok + aktif,
               labelStatus(statusStok(kendaraan[i].stok)));
    }
}

static void simulasiBiaya(const Sistem *s)
{
    char kode[KODE_UKURAN];
    int indeks;
    int lama;

    if (s == NULL) {
        return;
    }
    if (!bacaKode("Kode kendaraan: ", kode, sizeof kode)) {
        return;
    }
    indeks = indeksKendaraan(s->kendaraan, s->nKendaraan, kode);
    if (indeks < 0) {
        printf("Kendaraan %s tidak ditemukan.\n", kode);
        return;
    }
    if (!bacaAngka("Lama sewa (hari): ", 1, LAMA_MAKS, &lama)) {
        return;
    }
    printf("Estimasi biaya sewa %s selama %d hari: Rp%d\n", s->kendaraan[indeks].merk, lama,
           hitungBiaya(s->kendaraan[indeks].harga, lama));
}

static void tampilTerlaris(const Sistem *s)
{
    int indeks;

    if (s == NULL) {
        return;
    }
    indeks = indeksTerlaris(s->kendaraan, s->nKendaraan, s->penyewaan, s->nPenyewaan);
    if (indeks < 0) {
        puts("Belum ada transaksi penyewaan.");
        return;
    }
    printf("Kendaraan terlaris: %s - %s (%d kali disewa, pendapatan Rp%lld)\n",
           s->kendaraan[indeks].kode, s->kendaraan[indeks].merk,
           jumlahSewa(s->penyewaan, s->nPenyewaan, s->kendaraan[indeks].kode),
           pendapatanKendaraan(s->penyewaan, s->nPenyewaan, s->kendaraan[indeks].kode));
}

void menuFiturKhusus(Sistem *s)
{
    int pilihan;

    if (s == NULL) {
        return;
    }
    puts("\n1. Pengembalian kendaraan (hitung denda)");
    puts("2. Rekap pendapatan per kendaraan");
    puts("3. Kendaraan terlaris");
    puts("4. Laporan stok dan ketersediaan");
    puts("5. Simulasi biaya sewa");
    if (!bacaAngka("Pilih fitur: ", 1, 5, &pilihan)) {
        return;
    }
    switch (pilihan) {
    case 1:
        if (kembalikanKendaraan(s->kendaraan, s->nKendaraan, s->penyewaan, s->nPenyewaan)) {
            s->berubah = 1;
            simpanSemua(s);
        }
        break;
    case 2:
        rekapPendapatan(s->kendaraan, s->nKendaraan, s->penyewaan, s->nPenyewaan);
        break;
    case 3:
        tampilTerlaris(s);
        break;
    case 4:
        laporanStok(s->kendaraan, s->nKendaraan, s->penyewaan, s->nPenyewaan);
        break;
    default:
        simulasiBiaya(s);
        break;
    }
}
