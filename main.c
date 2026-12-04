#include <stdio.h>
#include <string.h>
#include "rental.h"

static void tampilMenuUtama(void)
{
    puts("\n========== SISTEM RENTAL KENDARAAN ==========");
    puts("1. Tampilkan data");
    puts("2. Tambah data");
    puts("3. Cari data kendaraan");
    puts("4. Urutkan data kendaraan");
    puts("5. Fitur khusus rental");
    puts("6. Simpan data");
    puts("0. Keluar");
}

static void keluarProgram(Sistem *s)
{
    if (s == NULL) {
        return;
    }
    if (s->berubah && bacaYaTidak("Ada perubahan yang belum disimpan. Simpan sekarang? (y/n): ")) {
        simpanSemua(s);
    }
    puts("Terima kasih telah menggunakan sistem rental kendaraan.");
}

int main(void)
{
    Sistem sistem;
    int pilihan;

    memset(&sistem, 0, sizeof sistem);
    muatData(&sistem);
    do {
        tampilMenuUtama();
        if (!bacaAngka("Pilihan: ", 0, 6, &pilihan)) {
            pilihan = 0;
        }
        switch (pilihan) {
        case 1:
            menuTampil(&sistem);
            break;
        case 2:
            menuTambah(&sistem);
            break;
        case 3:
            menuCari(&sistem);
            break;
        case 4:
            menuUrut(&sistem);
            break;
        case 5:
            menuFiturKhusus(&sistem);
            break;
        case 6:
            simpanSemua(&sistem);
            break;
        default:
            keluarProgram(&sistem);
            break;
        }
    } while (pilihan != 0);
    return 0;
}
