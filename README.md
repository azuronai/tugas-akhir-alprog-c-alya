# Simple Plant Watering Schedule
## Simple Plant Watering Schedule adalah program dengan fungsi utama mencatat daftar tanaman dengan kapasitas maksimal 30 input, menyortir tanaman sesuai urutan ID dan berdasarkan jadwal penyiraman terdekat, mencari nama tanaman, dan merekap keseluruhan tanaman dari lokasi penanaman dan jadwal penyiraman tanaman mana yang sudah terlewat yang harus segera disiram.

## Identitas Mahasiswa
**Nama:** Alya Zalfa Khairunnisa

**Kelas:** MKB 1A

**Mata Kuliah:** Algoritma dan Pemrograman

## Ringkasan Masalah, Pengguna, Solusi, dan Batasan
- **Ringkasan Masalah** Adanya proses penyamarataan jadwal penyiraman tanaman sehingga mengakibatkan tanaman tidak mendapat kebutuhan air sesuai dengan kebutuhannya, ada yang kelebihan sehingga tanah terlalu lembab dan mengundang jamur, ada pula yang terlalu kering dan berubah menjadi sarang semut. Kedua hal tersebut dapat membunuh tanaman.

- **Calon Pengguna** Penggemar (seseorang dengan hobi) berkebun skala kecil dan pengelola kebun skala kecil yang merawat berbagai tanaman di dalam ruangan (*indoor*) dan di luar ruangan (*outdoor*).

- **Solusi** Program yang dapat mencatat nama tanaman, lokasi penanaman, interval penyiraman, pengurutan jadwal penyiraman terdekat, pencarian tanaman, dan rekap tanaman.

- **Batasan Program** 

    1. Program hanya menerima input maksimal 30, membuat program tidak cocok bekerja di skala besar.
    2. Belum memiliki penyimpanan permanen, ketika program di tutup semua data akan hilang.
    3. Belum memiliki fitur ubah atau hapus data (*undo*).
    4. Hanya mencakup penyiraman dengan air tanpa pupuk.
    5. Berbasis terminal.


## Daftar Fitur dan Pemetaan Konsep
| Fitur Program | Konsep Pemrograman | Nama Fungsi / Struktur Data | Lokasi Berkas |
| :--- | :--- | :--- | :--- |
| Penyimpanan Data Tanaman | **Array of Struct** | `struct tanaman daftarTanaman[30]` | `src/main.c` |
| Menambah Tanaman | **Fungsi & Validasi Input** | `tambahTanaman()` | `src/main.c` |
| Menampilkan Semua Tanaman | **Fungsi & Iterasi Array** | `tampilkanSemuaTanaman()` | `src/main.c` |
| Mengurutkan Jadwal Penyiraman Terdekat | **Sorting (*Bubble Sort*)** | `jadwalPalingDekat()` | `src/main.c` |
| Cari Nama Tanaman | **Searching (*Linear Search*)** | `cariTanaman()` & `searchTanpaKapital()` | `src/main.c` |
| Rekap Hasil Penyiraman Harian | **Fungsi & Pengolahan Kondisi** | `hitungRekapStatus()` | `src/main.c` |

## Lingkungan Pengujian, Kompilasi, dan Cara Menjalankan
- **Lingkungan Pengujian:** Windows: VS Code, Kompilator GCC, Code::Blocks. dan Android: Coding C.
- **Kompilasi:** `gcc src/main.c -o simple-plant-watering-schedule`
- **Cara Menjalankan:** `./simple-plant-watering-schedule`

## Dokumentasi Proyek

## Link Video Presentasi

## Keterbatasan Program dan Sumber Pustaka/Kode yang digunakan
- **Keterbatasan Program** 
1. Data belum tersimpan secara permanen ke file (.txt/.csv) sehingga data akan menghilang ketika program di tutup. 
2. Belum ada fitur edit dan delete data tanaman.
3. Perhitungan jadwal masih manual berdasarkan input dari pengguna.
- **Sumber Pustaka/Referensi Kode**
1. Library C: '<stdio.h>', '<ctype.h>', dan '<string.h>'.
2. Referensi Kode: 
    - Array of struct: [referensi 1](https://youtu.be/ytwY379A8i8?si=vca6DicW9IEOVYe1), [referensi 2](https://www.petanikode.com/c-struct/), dan [Referensi 3](https://www.geeksforgeeks.org/c/c-array-of-structure/).
