#include <stdio.h>
#include <string.h>
#include "rental.h"

int cariSequential(const Kendaraan data[], int n, const char *kunci, int *jumlahBanding)
{
    int i;

    if (data == NULL || kunci == NULL || jumlahBanding == NULL) {
        return -1;
    }
    *jumlahBanding = 0;
    for (i = 0; i < n; i++) {
        (*jumlahBanding)++;
        if (strcmp(data[i].kode, kunci) == 0) {
            return i;
        }
    }
    return -1;
}

int cariBinary(const Kendaraan data[], int n, const char *kunci, int *jumlahBanding)
{
    int kiri = 0;
    int kanan = n - 1;
    int tengah;
    int hasil;

    if (data == NULL || kunci == NULL || jumlahBanding == NULL) {
        return -1;
    }
    *jumlahBanding = 0;
    while (kiri <= kanan) {
        tengah = kiri + (kanan - kiri) / 2;
        (*jumlahBanding)++;
        hasil = strcmp(data[tengah].kode, kunci);
        if (hasil == 0) {
            return tengah;
        }
        if (hasil < 0) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }
    return -1;
}

int indeksKendaraan(const Kendaraan data[], int n, const char *kode)
{
    int banding;

    return cariSequential(data, n, kode, &banding);
}

int indeksPenyewaan(const Penyewaan data[], int n, const char *id)
{
    int i;

    if (data == NULL || id == NULL) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        if (strcmp(data[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

void tukar(Kendaraan *a, Kendaraan *b)
{
    Kendaraan sementara;

    if (a == NULL || b == NULL) {
        return;
    }
    sementara = *a;
    *a = *b;
    *b = sementara;
}

void urutKode(Kendaraan data[], int n)
{
    int i;
    int j;
    int adaTukar;

    if (data == NULL) {
        return;
    }
    for (i = 0; i < n - 1; i++) {
        adaTukar = 0;
        for (j = 0; j < n - i - 1; j++) {
            if (strcmp(data[j].kode, data[j + 1].kode) > 0) {
                tukar(&data[j], &data[j + 1]);
                adaTukar = 1;
            }
        }
        if (!adaTukar) {
            break;
        }
    }
}

void urutHarga(Kendaraan data[], int n)
{
    int i;
    int j;
    int adaTukar;

    if (data == NULL) {
        return;
    }
    for (i = 0; i < n - 1; i++) {
        adaTukar = 0;
        for (j = 0; j < n - i - 1; j++) {
            if (data[j].harga < data[j + 1].harga) {
                tukar(&data[j], &data[j + 1]);
                adaTukar = 1;
            }
        }
        if (!adaTukar) {
            break;
        }
    }
}

int terurutKode(const Kendaraan data[], int n)
{
    int i;

    if (data == NULL) {
        return 0;
    }
    for (i = 0; i < n - 1; i++) {
        if (strcmp(data[i].kode, data[i + 1].kode) > 0) {
            return 0;
        }
    }
    return 1;
}

void menuCari(Sistem *s)
{
    char kunci[KODE_UKURAN];
    int metode;
    int indeks;
    int banding;

    if (s == NULL) {
        return;
    }
    if (s->nKendaraan == 0) {
        puts("Belum ada data kendaraan.");
        return;
    }
    puts("\n1. Sequential Search");
    puts("2. Binary Search");
    if (!bacaAngka("Pilih metode: ", 1, 2, &metode)) {
        return;
    }
    if (!bacaKode("Kode kendaraan yang dicari: ", kunci, sizeof kunci)) {
        return;
    }
    if (metode == 1) {
        indeks = cariSequential(s->kendaraan, s->nKendaraan, kunci, &banding);
    } else {
        if (!terurutKode(s->kendaraan, s->nKendaraan)) {
            urutKode(s->kendaraan, s->nKendaraan);
            s->berubah = 1;
            puts("Data diurutkan menaik berdasarkan kode terlebih dahulu.");
        }
        indeks = cariBinary(s->kendaraan, s->nKendaraan, kunci, &banding);
    }
    if (indeks < 0) {
        printf("Kode %s tidak ditemukan. Jumlah perbandingan: %d\n", kunci, banding);
        return;
    }
    printf("\nDitemukan pada indeks %d. Jumlah perbandingan: %d\n", indeks, banding);
    printf("Kode   : %s\nMerk   : %s\nJenis  : %s\nTahun  : %d\nHarga  : Rp%d/hari\nStok   : %d (%s)\n",
           s->kendaraan[indeks].kode, s->kendaraan[indeks].merk, s->kendaraan[indeks].jenis,
           s->kendaraan[indeks].tahun, s->kendaraan[indeks].harga, s->kendaraan[indeks].stok,
           labelStatus(statusStok(s->kendaraan[indeks].stok)));
}

void menuUrut(Sistem *s)
{
    int pilihan;

    if (s == NULL) {
        return;
    }
    if (s->nKendaraan == 0) {
        puts("Belum ada data kendaraan.");
        return;
    }
    puts("\n1. Kode kendaraan (menaik)");
    puts("2. Harga sewa per hari (menurun)");
    if (!bacaAngka("Pilih kriteria: ", 1, 2, &pilihan)) {
        return;
    }
    if (pilihan == 1) {
        urutKode(s->kendaraan, s->nKendaraan);
    } else {
        urutHarga(s->kendaraan, s->nKendaraan);
    }
    s->berubah = 1;
    puts("Data berhasil diurutkan.");
    tampilKendaraan(s->kendaraan, s->nKendaraan);
}
