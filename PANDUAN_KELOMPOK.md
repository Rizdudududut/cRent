# Panduan Kelompok: Sistem Rental Kendaraan

Proyek UAS Praktikum Dasar Pemrograman (SIM124103), UPN Veteran Jakarta.
Bahasa C, aplikasi konsol, data dalam file CSV, hanya pustaka standar.

**Jadwal:** pengumpulan luaran dan demo **9 Desember 2026**.
**Penilaian:** 70% nilai kelompok + 30% nilai individual.
**Di demo, setiap anggota wajib bisa:** tracing kode, menjelaskan kode, dan melakukan modifikasi kecil. Jadi tiap orang harus paham modulnya sendiri **dan** alur keseluruhan program.

---

## 1. Gambaran Singkat

Program ini mengelola rental kendaraan dengan dua entitas data yang saling berhubungan lewat `KodeKendaraan`:

| File | Kolom | Peran |
|---|---|---|
| `kendaraan.csv` | `KodeKendaraan,Merk,Jenis,Tahun,HargaPerHari,Stok` | Data master |
| `penyewaan.csv` | `IDSewa,KodeKendaraan,NamaPenyewa,LamaSewa,TotalBayar,Status,Denda` | Data transaksi |

Aturan data yang dipakai kode:
- `Status` penyewaan: `0` = sedang disewa, `1` = sudah dikembalikan.
- `Stok` pada kendaraan = jumlah unit yang **tersedia saat ini**. Stok berkurang saat disewa dan bertambah saat dikembalikan.
- Denda = `(hari terlambat) x (50% harga per hari)`.
- Status stok: `0` = Habis, `1-2` = Menipis, `3+` = Tersedia.

Menu program:

```
1. Tampilkan data
2. Tambah data (kendaraan / penyewaan)
3. Cari data kendaraan (Sequential / Binary)
4. Urutkan data kendaraan (kode menaik / harga menurun)
5. Fitur khusus rental (pengembalian + denda, rekap pendapatan,
                        kendaraan terlaris, laporan stok, simulasi biaya)
6. Simpan data
0. Keluar
```

---

## 2. Struktur File dan Cara Compile

```
rental_modular/
├── rental.h            kontrak bersama: konstanta, struct, semua prototype
├── main.c              orchestrator: menu utama dan alur program
├── modul_file.c        Anggota 1: baca/simpan CSV, validasi file
├── modul_input.c       Anggota 2: input, validasi, tampilan, tambah data
├── modul_cari_urut.c   Anggota 3: searching dan sorting
└── modul_rental.c      Anggota 4: fitur khusus rental dan perhitungan
```

**Compile (semua file sekaligus):**

```
gcc -std=c99 -Wall -Wextra -o rental main.c modul_file.c modul_input.c modul_cari_urut.c modul_rental.c
```

Jalankan dengan `./rental` (Linux/Mac) atau `rental.exe` (Windows). Taruh `kendaraan.csv` dan `penyewaan.csv` di folder yang sama dengan program. Kalau file belum ada, program menawarkan membuatnya.

**Syarat dari soal:** harus compile tanpa error dan tanpa warning. Cek dulu sebelum mengumpulkan.

---

## 3. Pembagian Tugas

| Anggota | File | Tanggung jawab | Kaitan dengan soal |
|---|---|---|---|
| **Anggota 1** | `modul_file.c` | Baca dan simpan CSV, penanganan file hilang/kosong/baris rusak, relasi antar entitas | Bagian I no. 2 (Penanganan file) |
| **Anggota 2** | `modul_input.c` | Input dan validasi, tampil data, tambah kendaraan, tambah penyewaan | Bagian I no. 1 (Modularisasi dan validasi) |
| **Anggota 3** | `modul_cari_urut.c` | Sequential dan Binary Search, Bubble Sort, fungsi `tukar` | Bagian II no. 3 dan 4 |
| **Anggota 4** | `modul_rental.c` | Function perhitungan, pengembalian dan denda, rekap, terlaris, laporan stok | Bagian I no. 1 (function ber-return) dan fitur khusus tema |
| **Bersama** | `main.c`, `rental.h` | Alur menu dan kontrak antar modul | Integrasi (spesifikasi c) |

Usul: pilih satu orang sebagai **integrator** (yang memegang `main.c` dan `rental.h`, serta menggabung laporan PDF). Disarankan Anggota 1.

---

## 4. Cara Kerja Program (Wajib Dipahami Semua)

Semua data hidup di memori dalam satu struct bernama `Sistem`:

```c
typedef struct {
    Kendaraan kendaraan[MAKS_KENDARAAN];
    int nKendaraan;
    Penyewaan penyewaan[MAKS_PENYEWAAN];
    int nPenyewaan;
    int berubah;
} Sistem;
```

- CSV **hanya dibaca saat program mulai** (`muatData`) dan **ditulis saat menyimpan** (`simpanSemua`).
- Selebihnya semua fitur bekerja pada array di memori.
- `berubah` adalah penanda ada perubahan yang belum disimpan (dipakai saat keluar).
- Setiap menu menerima pointer `Sistem *s`, sehingga perubahan yang dilakukan satu fitur langsung terlihat oleh fitur lain. Inilah yang menjaga **konsistensi** hasil pengurutan, penambahan data, dan penyimpanan.

Alur:

```
main.c
 ├─ muatData()            -> bacaKendaraan() lalu bacaPenyewaan()   [modul_file]
 └─ loop menu (switch)
     ├─ 1 menuTampil      [modul_input]
     ├─ 2 menuTambah      [modul_input]  -> simpanSemua() [modul_file]
     ├─ 3 menuCari        [modul_cari_urut]
     ├─ 4 menuUrut        [modul_cari_urut]
     ├─ 5 menuFiturKhusus [modul_rental] -> simpanSemua() setelah pengembalian
     ├─ 6 simpanSemua     [modul_file]
     └─ 0 keluarProgram   (tanya simpan jika ada perubahan)
```

Kendaraan **dimuat lebih dulu** daripada penyewaan, karena `bacaPenyewaan` memeriksa setiap `KodeKendaraan` terhadap data kendaraan yang sudah ada.

### Siapa memanggil fungsi siapa

| Dipanggil dari | Memanggil | Milik |
|---|---|---|
| `bacaKendaraan`, `bacaPenyewaan` (A1) | `pecahBaris`, `parseAngka`, `salinTeks`, `teksValid`, `kodeValid`, `potongSpasi`, `keHurufBesar`, `hapusAkhirBaris`, `bacaYaTidak` | A2 |
| `bacaKendaraan`, `bacaPenyewaan` (A1) | `indeksKendaraan`, `indeksPenyewaan` | A3 |
| `tambahKendaraan`, `sewaKendaraan` (A2) | `indeksKendaraan`, `indeksPenyewaan` | A3 |
| `sewaKendaraan` (A2) | `hitungBiaya` | A4 |
| `tampilKendaraan` (A2), `menuCari` (A3) | `labelStatus`, `statusStok` | A4 |
| `kembalikanKendaraan` (A4) | `bacaKode`, `bacaAngka` | A2 |
| `kembalikanKendaraan` (A4) | `indeksPenyewaan`, `indeksKendaraan` | A3 |
| `menuTambah` (A2), `menuFiturKhusus` (A4) | `simpanSemua` | A1 |

Karena saling bergantung, **jangan mengubah nama atau parameter fungsi di `rental.h` tanpa memberi tahu yang lain.**

---

## 5. Anggota 1: `modul_file.c` (Penanganan File)

### Fungsi

| Fungsi | Tugas |
|---|---|
| `bacaKendaraan(namaFile, data, maks)` | Membaca `kendaraan.csv` ke array. Mengembalikan jumlah data terbaca, atau **-1** jika file tidak bisa dibuka |
| `simpanKendaraan(namaFile, data, n)` | Menulis header dan semua data kendaraan ke CSV. Mengembalikan `n`, atau -1 jika gagal |
| `bacaPenyewaan(namaFile, data, maks, kendaraan, nKendaraan)` | Sama seperti di atas, ditambah cek relasi: kode kendaraan harus ada di data kendaraan |
| `simpanPenyewaan(namaFile, data, n)` | Menulis `penyewaan.csv` |
| `parseBarisKendaraan`, `parseBarisPenyewaan` (static) | Mengubah satu baris teks menjadi satu struct, sekaligus memvalidasi semua kolom |
| `tawarkanFileBaru` (static) | Jika file tidak ada, tanya user apakah mau dibuatkan file baru |
| `muatData(s)` | Memuat kedua file saat program mulai dan menampilkan ringkasannya |
| `simpanSemua(s)` | Menyimpan kedua file dan mereset penanda `berubah` |

### Yang harus kamu pahami

1. **Alur membaca file:** `fopen(..., "r")`, lalu `fgets` per baris, lalu `fclose`. Mode `"w"` pada simpan **menimpa seluruh isi file** dengan data yang ada di memori.
2. **Kenapa return -1 dan 0 dibedakan:** -1 berarti file tidak bisa dibuka (tidak ada), sedangkan 0 berarti file ada tetapi tidak berisi data valid. `muatData` memberi respons berbeda: menawarkan file baru vs menampilkan pesan "file kosong".
3. **Baris rusak tidak membuat program berhenti.** Baris dilewati dan nomor barisnya dilaporkan. Nomor baris dihitung dengan header sebagai baris 1.
4. **Tiga lapis pemeriksaan per baris:** jumlah kolom tepat, setiap nilai valid (rentang angka, teks tidak kosong), lalu pemeriksaan duplikat kunci.
5. **Integritas relasi:** pada `bacaPenyewaan`, kode kendaraan dicari dengan `indeksKendaraan`. Jika tidak ada, baris dilewati dan dilaporkan.
6. **Deteksi header:** jika baris 1 sama persis dengan konstanta `HEADER_KENDARAAN` / `HEADER_PENYEWAAN`, baris itu dilewati. Jika tidak, dianggap data.

### Contoh tracing

Baris `K013,rusak,baris`: `pecahBaris` menghasilkan 3 kolom, sedangkan yang diharapkan 6, sehingga `parseBarisKendaraan` mengembalikan 0. Program mencetak `Baris N rusak ... dilewati` lalu lanjut ke baris berikutnya.

### Ide kasus uji untuk laporan (bagian 5d)

| Kasus | Skenario | Expected |
|---|---|---|
| Normal | Kedua file ada dan valid | Semua data termuat, ringkasan jumlah tampil |
| Batas | File ada tetapi hanya berisi header | Pesan file kosong, program tetap jalan |
| Tidak valid | File tidak ada / ada baris dengan kode kendaraan yang tidak ada | Tawaran buat file baru / baris dilewati dan nomor barisnya dilaporkan |

### Kemungkinan pertanyaan dosen

- Kenapa `bacaPenyewaan` butuh parameter array kendaraan?
- Apa bedanya mode `"w"` dan `"a"`? Apa akibatnya jika `simpan` memakai `"a"`?
- Apa yang terjadi jika kolom nama mengandung koma? (Jawab: ditolak oleh `teksValid` karena koma dipakai sebagai pemisah CSV.)
- Modifikasi kecil: tambah satu kolom baru (misal `Warna`). Bagian yang berubah: struct di `rental.h`, konstanta header, `parseBaris...`, `simpan...`, dan tampilan.

---

## 6. Anggota 2: `modul_input.c` (Input, Validasi, Tampilan, Tambah Data)

### Fungsi

| Kelompok | Fungsi | Tugas |
|---|---|---|
| Utilitas teks | `hapusAkhirBaris` | Membuang `\n` dan `\r` di akhir string |
| | `potongSpasi` | Membuang spasi di depan dan belakang |
| | `keHurufBesar` | Mengubah ke huruf besar (agar `k001` dan `K001` dianggap sama) |
| | `salinTeks` | Menyalin string ke buffer hanya jika tidak kosong dan muat |
| | `teksValid` | Tidak kosong, tanpa koma, tanpa karakter kontrol |
| | `kodeValid` | Tidak kosong, hanya huruf dan angka |
| | `parseAngka` | Mengubah string ke int dengan `strtol`, lengkap dengan cek rentang |
| | `pecahBaris` | Memecah satu baris CSV menjadi kolom berdasarkan koma |
| Input keyboard | `bacaAngka`, `bacaTeks`, `bacaKode`, `bacaYaTidak` | Mengulang pertanyaan sampai input valid |
| | `bacaBaris`, `buangSisaBaris` (static) | Pembaca dasar berbasis `fgets` |
| Tampilan | `tampilKendaraan`, `tampilPenyewaan` | Mencetak tabel data |
| Tambah data | `tambahKendaraan` | Input kendaraan baru, kode tidak boleh duplikat |
| | `sewaKendaraan` | Membuat transaksi sewa, stok berkurang |
| | `buatIdSewa` (static) | Membuat ID unik `S001`, `S002`, dan seterusnya |
| Menu | `menuTampil`, `menuTambah` | Sub-menu untuk menu 1 dan 2 |

### Yang harus kamu pahami

1. **Kenapa `fgets` dan bukan `scanf`:** `scanf` bisa macet atau berulang tanpa henti jika user mengetik huruf saat diminta angka, dan menyisakan `\n` di buffer. `fgets` membaca satu baris utuh, lalu kita validasi sendiri.
2. **`parseAngka` memakai `strtol`** dengan pointer `akhir`. Jika setelah angka masih ada karakter sisa (misal `20x5`), `*akhir != '\0'` dan input ditolak.
3. **Pemeriksaan NULL pada pointer.** Hampir setiap fungsi dimulai dengan `if (x == NULL) return ...`. Ini diminta di soal (Bagian I no. 1d).
4. **`const` pada parameter** (`const Kendaraan data[]`) menandakan fungsi hanya membaca data, tidak mengubahnya.
5. **`int *n` pada `tambahKendaraan`:** jumlah data dikirim sebagai pointer supaya fungsi bisa menambah nilainya (`(*n)++`) dan perubahan terlihat di luar fungsi.
6. **Validasi rentang** memakai konstanta di `rental.h`: tahun 1990-2026, harga 50.000-5.000.000, stok maks 999, lama sewa 1-365 hari.
7. **Penyimpanan otomatis:** setelah tambah kendaraan / tambah penyewaan berhasil, `menuTambah` memanggil `simpanSemua`, sehingga data selalu terbaca lagi saat program dijalankan ulang (Bagian I no. 2d).

### Contoh tracing

`parseAngka("20x5", 1990, 2026, &tahun)`: `strtol` membaca `20` lalu berhenti di `x`, sehingga `*akhir` bukan `'\0'` dan fungsi mengembalikan 0. `bacaAngka` lalu mencetak pesan rentang dan mengulang pertanyaan.

### Ide kasus uji untuk laporan

| Fitur | Normal | Batas | Tidak valid |
|---|---|---|---|
| Tambah kendaraan | Kode baru, data lengkap, tersimpan | Tahun 1990 dan 2026, harga 50.000 | Kode duplikat / tahun `abc` / merk kosong |
| Tambah penyewaan | Sewa 3 hari, stok berkurang 1 | Sewa unit terakhir (stok jadi 0) | Kode tidak ada / stok habis |
| Tampil data | Data tampil rapi | Data kosong: muncul pesan | (n/a) |

### Kemungkinan pertanyaan dosen

- Apa bedanya `bacaKode` dan `bacaTeks`?
- Kenapa kode diubah ke huruf besar? (Supaya `strcmp` konsisten saat search dan sort.)
- Bagaimana `buatIdSewa` memastikan ID tidak kembar?
- Modifikasi kecil: ubah batas tahun, tambah validasi baru, atau ubah lebar kolom tabel.

---

## 7. Anggota 3: `modul_cari_urut.c` (Searching dan Sorting)

### Fungsi

| Fungsi | Tugas |
|---|---|
| `cariSequential(data, n, kunci, jumlahBanding)` | Mencari kode dari indeks 0 sampai ketemu. Mengembalikan indeks atau -1. Jumlah perbandingan dikembalikan lewat pointer |
| `cariBinary(data, n, kunci, jumlahBanding)` | Binary Search iteratif (kiri, kanan, tengah) |
| `indeksKendaraan`, `indeksPenyewaan` | Pencarian kunci di array, dipakai banyak fitur lain |
| `tukar(Kendaraan *a, Kendaraan *b)` | Menukar dua elemen lewat pointer |
| `urutKode` | Bubble Sort kode **menaik** |
| `urutHarga` | Bubble Sort harga **menurun** |
| `terurutKode` | Mengecek apakah data sudah urut menaik berdasarkan kode |
| `menuCari`, `menuUrut` | Sub-menu untuk menu 3 dan 4 |

### Yang harus kamu pahami

1. **Binary Search butuh data terurut** karena setiap langkah membuang separuh data berdasarkan perbandingan nilai tengah. Jika data tidak terurut, separuh yang dibuang bisa jadi berisi kuncinya. `menuCari` memanggil `terurutKode` dan, bila belum urut, menjalankan `urutKode` terlebih dahulu.
2. **Urutan string memakai `strcmp`**, baik di sorting maupun di Binary Search. Keduanya harus memakai aturan perbandingan yang sama.
3. **Bubble Sort dengan penanda `adaTukar`:** jika satu putaran tidak ada pertukaran, data sudah terurut dan perulangan berhenti lebih awal. Bubble Sort bersifat stabil.
4. **`tukar` memakai pointer** karena C mengirim parameter berdasarkan nilai. Tanpa pointer, penukaran hanya terjadi pada salinan.
5. **`jumlahBanding` dikembalikan lewat pointer** karena fungsi sudah memakai nilai balik untuk indeks.
6. **Dilarang memakai `qsort` dan `bsearch`** (soal). Kode ini murni buatan sendiri.

### Contoh tracing Binary Search

Data kendaraan terurut `K001` sampai `K012` (12 baris), cari `K001`:

| Langkah | kiri | kanan | tengah | Data di tengah | Keputusan |
|---|---|---|---|---|---|
| 1 | 0 | 11 | 5 | K006 | `K006 > K001`, geser `kanan = 4` |
| 2 | 0 | 4 | 2 | K003 | `K003 > K001`, geser `kanan = 1` |
| 3 | 0 | 1 | 0 | K001 | ketemu |

Total **3 perbandingan**.

### Data untuk laporan (bagian 5a)

Pada `kendaraan.csv` contoh (12 baris, terurut kode), jumlah perbandingan hasil uji program:

| Kasus | Kunci | Sequential | Binary |
|---|---|---|---|
| Pertama | K001 | 1 | 3 |
| Tengah | K006 | 6 | 1 |
| Terakhir | K012 | 12 | 4 |
| Tidak ada | K999 | 12 | 4 |

Jalankan ulang di program untuk memastikan angkanya sama sebelum masuk laporan.

### Bahan analisis untuk laporan (bagian 5b dan 5c)

- **Sequential tetap lebih tepat** bila data kecil, data tidak terurut, atau data sering berubah sehingga biaya mengurutkan ulang lebih besar daripada keuntungan pencarian.
- **Big-O Bubble Sort:** terburuk dan rata-rata **O(n^2)**, terbaik **O(n)** (karena ada penanda `adaTukar`, saat data sudah urut).
- **Jika data 10.000 baris:** jumlah perbandingan terburuk sekitar `n(n-1)/2` = 49.995.000, jauh lebih besar daripada 12 baris (66). Bubble Sort menjadi lambat, dan algoritma seperti Merge/Quick Sort (O(n log n)) lebih cocok.
- **Pencarian pada 10.000 baris:** Sequential sampai 10.000 perbandingan, Binary sekitar 14 (O(log n)).

### Ide kasus uji untuk laporan

| Fitur | Normal | Batas | Tidak valid |
|---|---|---|---|
| Cari | Kode ada | Kode pertama dan terakhir | Kode tidak ada / karakter simbol |
| Urut | Urut kode menaik, urut harga menurun | Data hanya 1 baris / sudah terurut | Data kosong: muncul pesan |

### Kemungkinan pertanyaan dosen

- Kenapa `tengah = kiri + (kanan - kiri) / 2`, bukan `(kiri + kanan) / 2`? (Menghindari overflow.)
- Apa yang terjadi jika Binary Search dijalankan pada data tak terurut?
- Modifikasi kecil: ubah `urutHarga` jadi menaik (ubah operator pembanding), urutkan berdasarkan stok, atau cari berdasarkan merk.

---

## 8. Anggota 4: `modul_rental.c` (Fitur Khusus dan Perhitungan)

### Fungsi

| Fungsi | Tipe balik | Tugas |
|---|---|---|
| `hitungBiaya(harga, lama)` | `int` | Total biaya sewa = harga x lama |
| `hitungDenda(harga, lamaSewa, lamaAktual)` | `int` | Denda keterlambatan; 0 jika tidak terlambat |
| `statusStok(stok)` | `char` | `'H'` habis, `'M'` menipis, `'T'` tersedia |
| `labelStatus(status)` | `const char *` | Mengubah kode status menjadi teks |
| `totalPendapatan(data, n)` | `long long` | Jumlah semua `total + denda` |
| `pendapatanKendaraan(data, n, kode)` | `long long` | Pendapatan satu kendaraan |
| `jumlahSewa(data, n, kode)` | `int` | Berapa kali kendaraan disewa |
| `jumlahAktif(data, n, kode)` | `int` | Berapa unit sedang disewa |
| `indeksTerlaris(...)` | `int` | Indeks kendaraan paling sering disewa, atau -1 |
| `kembalikanKendaraan(...)` | `int` | Proses pengembalian: hitung denda, ubah status, stok bertambah |
| `rekapPendapatan(...)` | `void` | Tabel pendapatan per kendaraan beserta totalnya |
| `laporanStok(...)` | `void` | Tabel tersedia / disewa / total unit per kendaraan |
| `simulasiBiaya`, `tampilTerlaris` (static) | `void` | Pembantu untuk menu |
| `menuFiturKhusus(s)` | `void` | Sub-menu untuk menu 5 |

### Yang harus kamu pahami

1. **Function dengan parameter dan nilai balik** (syarat soal Bagian I no. 1a): `hitungBiaya` (int), `statusStok` (char), `totalPendapatan` (long long) adalah contoh yang bisa kamu tunjukkan saat demo.
2. **Rumus denda:** `(lamaAktual - lamaSewa) x (harga x PERSEN_DENDA / 100)`. `PERSEN_DENDA` ada di `rental.h` (nilai 50).
3. **Pola perulangan agregat:** menjumlah (`total +=`), menghitung (`jumlah++`), dan mencari nilai terbesar (`indeksTerlaris`). Ketiganya adalah rekap data (rata-rata, total, nilai tertinggi) seperti yang disebut soal.
4. **Kenapa `long long`:** jumlah banyak transaksi bisa melebihi batas `int` (sekitar 2,1 miliar).
5. **Pengembalian mengubah dua tempat sekaligus:** status penyewaan menjadi 1 dan stok kendaraan bertambah 1. Setelah itu `menuFiturKhusus` memanggil `simpanSemua`.
6. **Pencegahan pengembalian ganda:** jika `status == 1`, pengembalian ditolak.

### Contoh tracing denda

Kendaraan harga 600.000/hari, disewa 3 hari, dikembalikan setelah 5 hari:
`(5 - 3) x (600000 x 50 / 100)` = `2 x 300000` = **Rp600.000**. Total bayar = 1.800.000 + 600.000 = 2.400.000.

### Ide kasus uji untuk laporan

| Fitur | Normal | Batas | Tidak valid |
|---|---|---|---|
| Pengembalian | Tepat waktu, denda 0 | Terlambat 1 hari | ID tidak ada / sudah dikembalikan |
| Rekap pendapatan | Ada beberapa transaksi | Belum ada transaksi (semua 0) | (n/a) |
| Terlaris | Ada satu pemenang | Belum ada transaksi: muncul pesan | (n/a) |
| Laporan stok | Stok campuran | Stok 0 tampil "Habis" | Data kosong: muncul pesan |
| Simulasi biaya | Kode ada, 3 hari | Lama sewa 1 dan 365 | Kode tidak ada / lama 0 |

### Kemungkinan pertanyaan dosen

- Kenapa `hitungDenda` mengembalikan 0 jika `lamaAktual <= lamaSewa`?
- Apa yang terjadi pada stok saat sewa dan saat kembali?
- Modifikasi kecil: ubah denda jadi 100%, ubah batas "Menipis" (`STOK_MENIPIS`), atau tambah status baru pada `statusStok`.

---

## 9. Aturan Kerja Bersama

1. **`rental.h` adalah kontrak.** Jangan ubah nama fungsi, parameter, atau struct tanpa kabar ke yang lain. Jika menambah fungsi publik, tambahkan prototype-nya di `rental.h`.
2. **Tanpa komentar di kode** (gaya yang sudah dipakai). Tulis nama fungsi dan variabel yang jelas.
3. **Compile semua file bersama** dengan perintah di bagian 2 dan pastikan **nol warning** sebelum menyerahkan perubahan.
4. **Uji lewat program utuh.** Modul tidak bisa dijalankan sendiri karena tidak ada `main`; uji lewat menu setelah semua file digabung.
5. **Jangan edit file modul orang lain** tanpa bilang. Jika menemukan bug, laporkan ke pemiliknya.
6. Gunakan data contoh (`kendaraan.csv`, `penyewaan.csv`) untuk uji. **Backup dulu** sebelum eksperimen, karena program menimpa file CSV saat menyimpan.

---

## 10. Pembagian Laporan PDF (Bagian II no. 5, bobot 20%)

| Bagian laporan | Penanggung jawab |
|---|---|
| 5a. Tabel perbandingan Sequential vs Binary (4 kasus) | Anggota 3 |
| 5b. Alasan Binary Search butuh data terurut, kapan Sequential lebih tepat | Anggota 3 |
| 5c. Big-O Bubble Sort dan dampak pada 10.000 baris | Anggota 3 |
| 5d. Tabel uji (normal, batas, tidak valid; kolom expected dan actual) | Tiap anggota untuk fitur modulnya |
| 5e. Evaluasi: kelebihan, keterbatasan, usulan pengembangan | Dikerjakan bersama |
| Penggabungan menjadi satu PDF | Integrator |

Pembagian ini bisa disesuaikan, tetapi usahakan seimbang. Format tabel uji:

| No | Fitur | Kasus | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|

---

## 11. Tabel Kontribusi Anggota (Luaran Wajib)

| Nama | NIM | Modul | Fungsi yang dikerjakan | Bagian laporan |
|---|---|---|---|---|
| (Anggota 1) | | `modul_file.c` | | |
| (Anggota 2) | | `modul_input.c` | | |
| (Anggota 3) | | `modul_cari_urut.c` | | |
| (Anggota 4) | | `modul_rental.c` | | |

---

## 12. Checklist Sebelum Demo (9 Desember 2026)

- [ ] Compile bersih tanpa error dan tanpa warning
- [ ] Program berjalan dari menu utama, semua menu bisa dipanggil
- [ ] Tambah data, tutup program, buka lagi: data masih ada
- [ ] Uji file hilang, file kosong, dan baris rusak
- [ ] Binary Search dan Sequential menampilkan jumlah perbandingan
- [ ] Laporan PDF lengkap (5a sampai 5e)
- [ ] Tabel kontribusi terisi
- [ ] Luaran dikumpulkan lewat leads: kode sumber, contoh file laporan, tabel kontribusi
- [ ] **Setiap anggota** bisa menjelaskan modulnya sendiri, melakukan tracing satu fungsi, dan membuat modifikasi kecil tanpa melihat catatan
- [ ] Setiap anggota juga paham alur keseluruhan (bagian 4 di dokumen ini)
