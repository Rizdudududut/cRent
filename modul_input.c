#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "rental.h"

void hapusAkhirBaris(char *teks)
{
    size_t panjang;

    if (teks == NULL) {
        return;
    }
    panjang = strlen(teks);
    while (panjang > 0 && (teks[panjang - 1] == '\n' || teks[panjang - 1] == '\r')) {
        teks[--panjang] = '\0';
    }
}

void potongSpasi(char *teks)
{
    size_t awal = 0;
    size_t panjang;

    if (teks == NULL) {
        return;
    }
    while (isspace((unsigned char)teks[awal])) {
        awal++;
    }
    if (awal > 0) {
        memmove(teks, teks + awal, strlen(teks + awal) + 1);
    }
    panjang = strlen(teks);
    while (panjang > 0 && isspace((unsigned char)teks[panjang - 1])) {
        teks[--panjang] = '\0';
    }
}

void keHurufBesar(char *teks)
{
    if (teks == NULL) {
        return;
    }
    for (; *teks != '\0'; teks++) {
        *teks = (char)toupper((unsigned char)*teks);
    }
}

static void buangSisaBaris(void)
{
    int karakter;

    do {
        karakter = getchar();
    } while (karakter != '\n' && karakter != EOF);
}

int salinTeks(char *tujuan, size_t ukuran, const char *sumber)
{
    size_t panjang;

    if (tujuan == NULL || sumber == NULL) {
        return 0;
    }
    panjang = strlen(sumber);
    if (panjang == 0 || panjang >= ukuran) {
        return 0;
    }
    memcpy(tujuan, sumber, panjang + 1);
    return 1;
}

int teksValid(const char *teks)
{
    if (teks == NULL || *teks == '\0') {
        return 0;
    }
    for (; *teks != '\0'; teks++) {
        if (*teks == ',' || iscntrl((unsigned char)*teks)) {
            return 0;
        }
    }
    return 1;
}

int kodeValid(const char *teks)
{
    if (teks == NULL || *teks == '\0') {
        return 0;
    }
    for (; *teks != '\0'; teks++) {
        if (!isalnum((unsigned char)*teks)) {
            return 0;
        }
    }
    return 1;
}

int parseAngka(const char *teks, int minimal, int maksimal, int *hasil)
{
    char *akhir;
    long nilai;

    if (teks == NULL || hasil == NULL || *teks == '\0') {
        return 0;
    }
    errno = 0;
    nilai = strtol(teks, &akhir, 10);
    if (errno != 0 || *akhir != '\0' || nilai < minimal || nilai > maksimal) {
        return 0;
    }
    *hasil = (int)nilai;
    return 1;
}

int pecahBaris(char *baris, char *kolom[], int maksKolom)
{
    int jumlah = 0;
    char *posisi;

    if (baris == NULL || kolom == NULL) {
        return 0;
    }
    kolom[jumlah++] = baris;
    for (posisi = baris; *posisi != '\0'; posisi++) {
        if (*posisi == ',') {
            *posisi = '\0';
            if (jumlah >= maksKolom) {
                return maksKolom + 1;
            }
            kolom[jumlah++] = posisi + 1;
        }
    }
    return jumlah;
}

static int bacaBaris(const char *pesan, char *buffer, int ukuran)
{
    size_t panjang;

    if (pesan == NULL || buffer == NULL || ukuran <= 1) {
        return 0;
    }
    printf("%s", pesan);
    fflush(stdout);
    if (fgets(buffer, ukuran, stdin) == NULL) {
        return 0;
    }
    panjang = strlen(buffer);
    if (panjang > 0 && buffer[panjang - 1] == '\n') {
        buffer[panjang - 1] = '\0';
    } else {
        buangSisaBaris();
    }
    hapusAkhirBaris(buffer);
    potongSpasi(buffer);
    return 1;
}

int bacaAngka(const char *pesan, int minimal, int maksimal, int *hasil)
{
    char masukan[UKURAN_INPUT];

    if (pesan == NULL || hasil == NULL) {
        return 0;
    }
    for (;;) {
        if (!bacaBaris(pesan, masukan, (int)sizeof masukan)) {
            return 0;
        }
        if (parseAngka(masukan, minimal, maksimal, hasil)) {
            return 1;
        }
        printf("Input tidak valid. Masukkan angka %d sampai %d.\n", minimal, maksimal);
    }
}

int bacaTeks(const char *pesan, char *hasil, size_t ukuran)
{
    char masukan[UKURAN_INPUT];

    if (pesan == NULL || hasil == NULL) {
        return 0;
    }
    for (;;) {
        if (!bacaBaris(pesan, masukan, (int)sizeof masukan)) {
            return 0;
        }
        if (teksValid(masukan) && salinTeks(hasil, ukuran, masukan)) {
            return 1;
        }
        printf("Input tidak valid (tidak boleh kosong, tanpa koma, maksimal %d karakter).\n", (int)ukuran - 1);
    }
}

int bacaKode(const char *pesan, char *hasil, size_t ukuran)
{
    char masukan[UKURAN_INPUT];

    if (pesan == NULL || hasil == NULL) {
        return 0;
    }
    for (;;) {
        if (!bacaBaris(pesan, masukan, (int)sizeof masukan)) {
            return 0;
        }
        if (kodeValid(masukan) && salinTeks(hasil, ukuran, masukan)) {
            keHurufBesar(hasil);
            return 1;
        }
        printf("Kode tidak valid (huruf/angka saja, maksimal %d karakter).\n", (int)ukuran - 1);
    }
}

int bacaYaTidak(const char *pesan)
{
    char masukan[UKURAN_INPUT];

    if (pesan == NULL) {
        return 0;
    }
    for (;;) {
        if (!bacaBaris(pesan, masukan, (int)sizeof masukan)) {
            return 0;
        }
        if (strlen(masukan) == 1 && toupper((unsigned char)masukan[0]) == 'Y') {
            return 1;
        }
        if (strlen(masukan) == 1 && toupper((unsigned char)masukan[0]) == 'N') {
            return 0;
        }
        puts("Jawab dengan y atau n.");
    }
}

static void buatIdSewa(const Penyewaan data[], int n, char *id, size_t ukuran)
{
    char kandidat[16];
    int nomor = n + 1;

    do {
        snprintf(kandidat, sizeof kandidat, "S%03d", nomor);
        nomor++;
    } while (indeksPenyewaan(data, n, kandidat) >= 0);
    salinTeks(id, ukuran, kandidat);
}

void tampilKendaraan(const Kendaraan data[], int n)
{
    int i;

    if (data == NULL) {
        return;
    }
    if (n == 0) {
        puts("Belum ada data kendaraan.");
        return;
    }
    printf("\n%-4s %-9s %-20s %-12s %-6s %12s %5s  %-9s\n", "No", "Kode", "Merk", "Jenis", "Tahun", "Harga/Hari", "Stok", "Status");
    printf("--------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-4d %-9s %-20s %-12s %-6d %12d %5d  %-9s\n", i + 1, data[i].kode, data[i].merk,
               data[i].jenis, data[i].tahun, data[i].harga, data[i].stok,
               labelStatus(statusStok(data[i].stok)));
    }
}

void tampilPenyewaan(const Penyewaan data[], int n)
{
    int i;

    if (data == NULL) {
        return;
    }
    if (n == 0) {
        puts("Belum ada data penyewaan.");
        return;
    }
    printf("\n%-4s %-9s %-9s %-20s %5s %12s %-8s %10s\n", "No", "ID", "Kode", "Penyewa", "Lama", "Total", "Status", "Denda");
    printf("--------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-4d %-9s %-9s %-20s %5d %12d %-8s %10d\n", i + 1, data[i].id, data[i].kode,
               data[i].nama, data[i].lama, data[i].total,
               data[i].status == 0 ? "Disewa" : "Kembali", data[i].denda);
    }
}

int tambahKendaraan(Kendaraan data[], int *n, int maks)
{
    Kendaraan baru;

    if (data == NULL || n == NULL) {
        return 0;
    }
    if (*n >= maks) {
        puts("Kapasitas data kendaraan penuh.");
        return 0;
    }
    for (;;) {
        if (!bacaKode("Kode kendaraan: ", baru.kode, sizeof baru.kode)) {
            return 0;
        }
        if (indeksKendaraan(data, *n, baru.kode) < 0) {
            break;
        }
        puts("Kode sudah digunakan, masukkan kode lain.");
    }
    if (!bacaTeks("Merk/model: ", baru.merk, sizeof baru.merk)) {
        return 0;
    }
    if (!bacaTeks("Jenis (mis. Mobil/Motor): ", baru.jenis, sizeof baru.jenis)) {
        return 0;
    }
    if (!bacaAngka("Tahun produksi: ", TAHUN_MIN, TAHUN_MAKS, &baru.tahun)) {
        return 0;
    }
    if (!bacaAngka("Harga sewa per hari: ", HARGA_MIN, HARGA_MAKS, &baru.harga)) {
        return 0;
    }
    if (!bacaAngka("Jumlah unit (stok): ", 0, STOK_MAKS, &baru.stok)) {
        return 0;
    }
    data[*n] = baru;
    (*n)++;
    puts("Kendaraan berhasil ditambahkan.");
    return 1;
}

int sewaKendaraan(Kendaraan kendaraan[], int nKendaraan, Penyewaan sewa[], int *nSewa, int maks)
{
    char kode[KODE_UKURAN];
    char nama[NAMA_UKURAN];
    Penyewaan baru;
    int indeks;
    int lama;

    if (kendaraan == NULL || sewa == NULL || nSewa == NULL) {
        return 0;
    }
    if (*nSewa >= maks) {
        puts("Kapasitas data penyewaan penuh.");
        return 0;
    }
    if (nKendaraan == 0) {
        puts("Belum ada kendaraan yang bisa disewa.");
        return 0;
    }
    if (!bacaKode("Kode kendaraan yang disewa: ", kode, sizeof kode)) {
        return 0;
    }
    indeks = indeksKendaraan(kendaraan, nKendaraan, kode);
    if (indeks < 0) {
        printf("Kendaraan %s tidak ditemukan.\n", kode);
        return 0;
    }
    if (kendaraan[indeks].stok <= 0) {
        printf("Stok kendaraan %s habis.\n", kode);
        return 0;
    }
    if (!bacaTeks("Nama penyewa: ", nama, sizeof nama)) {
        return 0;
    }
    if (!bacaAngka("Lama sewa (hari): ", 1, LAMA_MAKS, &lama)) {
        return 0;
    }
    buatIdSewa(sewa, *nSewa, baru.id, sizeof baru.id);
    salinTeks(baru.kode, sizeof baru.kode, kode);
    salinTeks(baru.nama, sizeof baru.nama, nama);
    baru.lama = lama;
    baru.total = hitungBiaya(kendaraan[indeks].harga, lama);
    baru.status = 0;
    baru.denda = 0;
    sewa[*nSewa] = baru;
    (*nSewa)++;
    kendaraan[indeks].stok--;
    printf("\nPenyewaan berhasil. ID: %s | %s %s | %d hari | Total: Rp%d\n", baru.id,
           kendaraan[indeks].merk, kendaraan[indeks].kode, baru.lama, baru.total);
    return 1;
}

void menuTampil(const Sistem *s)
{
    int pilihan;

    if (s == NULL) {
        return;
    }
    puts("\n1. Data kendaraan");
    puts("2. Data penyewaan");
    if (!bacaAngka("Pilih data: ", 1, 2, &pilihan)) {
        return;
    }
    if (pilihan == 1) {
        tampilKendaraan(s->kendaraan, s->nKendaraan);
    } else {
        tampilPenyewaan(s->penyewaan, s->nPenyewaan);
    }
}

void menuTambah(Sistem *s)
{
    int pilihan;
    int berhasil;

    if (s == NULL) {
        return;
    }
    puts("\n1. Tambah kendaraan");
    puts("2. Tambah penyewaan");
    if (!bacaAngka("Pilih data: ", 1, 2, &pilihan)) {
        return;
    }
    if (pilihan == 1) {
        berhasil = tambahKendaraan(s->kendaraan, &s->nKendaraan, MAKS_KENDARAAN);
    } else {
        berhasil = sewaKendaraan(s->kendaraan, s->nKendaraan, s->penyewaan, &s->nPenyewaan, MAKS_PENYEWAAN);
    }
    if (berhasil) {
        s->berubah = 1;
        simpanSemua(s);
    }
}
