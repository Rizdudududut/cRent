#include <stdio.h>
#include <string.h>
#include "rental.h"

static int parseBarisKendaraan(char *baris, Kendaraan *hasil)
{
    char *kolom[6];
    int i;

    if (baris == NULL || hasil == NULL) {
        return 0;
    }
    if (pecahBaris(baris, kolom, 6) != 6) {
        return 0;
    }
    for (i = 0; i < 6; i++) {
        potongSpasi(kolom[i]);
    }
    if (!kodeValid(kolom[0]) || !teksValid(kolom[1]) || !teksValid(kolom[2])) {
        return 0;
    }
    if (!salinTeks(hasil->kode, sizeof hasil->kode, kolom[0])) {
        return 0;
    }
    keHurufBesar(hasil->kode);
    if (!salinTeks(hasil->merk, sizeof hasil->merk, kolom[1])) {
        return 0;
    }
    if (!salinTeks(hasil->jenis, sizeof hasil->jenis, kolom[2])) {
        return 0;
    }
    if (!parseAngka(kolom[3], TAHUN_MIN, TAHUN_MAKS, &hasil->tahun)) {
        return 0;
    }
    if (!parseAngka(kolom[4], HARGA_MIN, HARGA_MAKS, &hasil->harga)) {
        return 0;
    }
    if (!parseAngka(kolom[5], 0, STOK_MAKS, &hasil->stok)) {
        return 0;
    }
    return 1;
}

static int parseBarisPenyewaan(char *baris, Penyewaan *hasil)
{
    char *kolom[7];
    int i;

    if (baris == NULL || hasil == NULL) {
        return 0;
    }
    if (pecahBaris(baris, kolom, 7) != 7) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        potongSpasi(kolom[i]);
    }
    if (!kodeValid(kolom[0]) || !kodeValid(kolom[1]) || !teksValid(kolom[2])) {
        return 0;
    }
    if (!salinTeks(hasil->id, sizeof hasil->id, kolom[0])) {
        return 0;
    }
    keHurufBesar(hasil->id);
    if (!salinTeks(hasil->kode, sizeof hasil->kode, kolom[1])) {
        return 0;
    }
    keHurufBesar(hasil->kode);
    if (!salinTeks(hasil->nama, sizeof hasil->nama, kolom[2])) {
        return 0;
    }
    if (!parseAngka(kolom[3], 1, LAMA_MAKS, &hasil->lama)) {
        return 0;
    }
    if (!parseAngka(kolom[4], 0, NILAI_MAKS, &hasil->total)) {
        return 0;
    }
    if (!parseAngka(kolom[5], 0, 1, &hasil->status)) {
        return 0;
    }
    if (!parseAngka(kolom[6], 0, NILAI_MAKS, &hasil->denda)) {
        return 0;
    }
    return 1;
}

int bacaKendaraan(const char *namaFile, Kendaraan data[], int maks)
{
    FILE *berkas;
    char baris[PANJANG_BARIS];
    Kendaraan sementara;
    int jumlah = 0;
    int nomorBaris = 0;

    if (namaFile == NULL || data == NULL || maks <= 0) {
        return -1;
    }
    berkas = fopen(namaFile, "r");
    if (berkas == NULL) {
        return -1;
    }
    while (fgets(baris, sizeof baris, berkas) != NULL) {
        nomorBaris++;
        hapusAkhirBaris(baris);
        if (nomorBaris == 1 && strcmp(baris, HEADER_KENDARAAN) == 0) {
            continue;
        }
        if (baris[0] == '\0') {
            continue;
        }
        if (!parseBarisKendaraan(baris, &sementara)) {
            printf("[%s] Baris %d rusak (kolom kurang atau nilai tidak valid), dilewati.\n", namaFile, nomorBaris);
            continue;
        }
        if (indeksKendaraan(data, jumlah, sementara.kode) >= 0) {
            printf("[%s] Baris %d memiliki kode duplikat, dilewati.\n", namaFile, nomorBaris);
            continue;
        }
        if (jumlah >= maks) {
            printf("[%s] Baris %d melebihi kapasitas, dilewati.\n", namaFile, nomorBaris);
            continue;
        }
        data[jumlah++] = sementara;
    }
    fclose(berkas);
    return jumlah;
}

int simpanKendaraan(const char *namaFile, const Kendaraan data[], int n)
{
    FILE *berkas;
    int i;

    if (namaFile == NULL || data == NULL || n < 0) {
        return -1;
    }
    berkas = fopen(namaFile, "w");
    if (berkas == NULL) {
        return -1;
    }
    fprintf(berkas, "%s\n", HEADER_KENDARAAN);
    for (i = 0; i < n; i++) {
        fprintf(berkas, "%s,%s,%s,%d,%d,%d\n", data[i].kode, data[i].merk, data[i].jenis,
                data[i].tahun, data[i].harga, data[i].stok);
    }
    if (fclose(berkas) != 0) {
        return -1;
    }
    return n;
}

int bacaPenyewaan(const char *namaFile, Penyewaan data[], int maks, const Kendaraan kendaraan[], int nKendaraan)
{
    FILE *berkas;
    char baris[PANJANG_BARIS];
    Penyewaan sementara;
    int jumlah = 0;
    int nomorBaris = 0;

    if (namaFile == NULL || data == NULL || kendaraan == NULL || maks <= 0) {
        return -1;
    }
    berkas = fopen(namaFile, "r");
    if (berkas == NULL) {
        return -1;
    }
    while (fgets(baris, sizeof baris, berkas) != NULL) {
        nomorBaris++;
        hapusAkhirBaris(baris);
        if (nomorBaris == 1 && strcmp(baris, HEADER_PENYEWAAN) == 0) {
            continue;
        }
        if (baris[0] == '\0') {
            continue;
        }
        if (!parseBarisPenyewaan(baris, &sementara)) {
            printf("[%s] Baris %d rusak (kolom kurang atau nilai tidak valid), dilewati.\n", namaFile, nomorBaris);
            continue;
        }
        if (indeksKendaraan(kendaraan, nKendaraan, sementara.kode) < 0) {
            printf("[%s] Baris %d merujuk kendaraan %s yang tidak ada, dilewati.\n", namaFile, nomorBaris, sementara.kode);
            continue;
        }
        if (indeksPenyewaan(data, jumlah, sementara.id) >= 0) {
            printf("[%s] Baris %d memiliki ID duplikat, dilewati.\n", namaFile, nomorBaris);
            continue;
        }
        if (jumlah >= maks) {
            printf("[%s] Baris %d melebihi kapasitas, dilewati.\n", namaFile, nomorBaris);
            continue;
        }
        data[jumlah++] = sementara;
    }
    fclose(berkas);
    return jumlah;
}

int simpanPenyewaan(const char *namaFile, const Penyewaan data[], int n)
{
    FILE *berkas;
    int i;

    if (namaFile == NULL || data == NULL || n < 0) {
        return -1;
    }
    berkas = fopen(namaFile, "w");
    if (berkas == NULL) {
        return -1;
    }
    fprintf(berkas, "%s\n", HEADER_PENYEWAAN);
    for (i = 0; i < n; i++) {
        fprintf(berkas, "%s,%s,%s,%d,%d,%d,%d\n", data[i].id, data[i].kode, data[i].nama,
                data[i].lama, data[i].total, data[i].status, data[i].denda);
    }
    if (fclose(berkas) != 0) {
        return -1;
    }
    return n;
}

static void tawarkanFileBaru(const char *namaFile, const char *header)
{
    FILE *berkas;

    if (namaFile == NULL || header == NULL) {
        return;
    }
    printf("File %s tidak ditemukan.\n", namaFile);
    printf("Buat file baru %s? ", namaFile);
    if (!bacaYaTidak("(y/n): ")) {
        puts("File tidak dibuat, program dilanjutkan dengan data kosong.");
        return;
    }
    berkas = fopen(namaFile, "w");
    if (berkas == NULL) {
        puts("File baru gagal dibuat, program dilanjutkan dengan data kosong.");
        return;
    }
    fprintf(berkas, "%s\n", header);
    fclose(berkas);
    printf("File %s berhasil dibuat.\n", namaFile);
}

void muatData(Sistem *s)
{
    int hasil;

    if (s == NULL) {
        return;
    }
    hasil = bacaKendaraan(FILE_KENDARAAN, s->kendaraan, MAKS_KENDARAAN);
    if (hasil < 0) {
        tawarkanFileBaru(FILE_KENDARAAN, HEADER_KENDARAAN);
        hasil = 0;
    } else if (hasil == 0) {
        printf("File %s kosong, belum ada data kendaraan yang valid.\n", FILE_KENDARAAN);
    }
    s->nKendaraan = hasil;

    hasil = bacaPenyewaan(FILE_PENYEWAAN, s->penyewaan, MAKS_PENYEWAAN, s->kendaraan, s->nKendaraan);
    if (hasil < 0) {
        tawarkanFileBaru(FILE_PENYEWAAN, HEADER_PENYEWAAN);
        hasil = 0;
    } else if (hasil == 0) {
        printf("File %s kosong, belum ada data penyewaan yang valid.\n", FILE_PENYEWAAN);
    }
    s->nPenyewaan = hasil;
    s->berubah = 0;
    printf("Data dimuat: %d kendaraan, %d penyewaan.\n", s->nKendaraan, s->nPenyewaan);
}

int simpanSemua(Sistem *s)
{
    if (s == NULL) {
        return 0;
    }
    if (simpanKendaraan(FILE_KENDARAAN, s->kendaraan, s->nKendaraan) < 0 ||
        simpanPenyewaan(FILE_PENYEWAAN, s->penyewaan, s->nPenyewaan) < 0) {
        puts("Gagal menyimpan data ke file.");
        return 0;
    }
    s->berubah = 0;
    printf("Data tersimpan: %d kendaraan, %d penyewaan.\n", s->nKendaraan, s->nPenyewaan);
    return 1;
}
