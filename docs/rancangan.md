# Rancangan dan Progres

## Psuedocode
```
ALGORITMA Simple_Plant_Watering_Schedule_

DEKLARASI:
    STRUKTUR tanaman
        idTanaman : integer
        namaTanaman : string
        lokasiPenanaman : string
        jadwalPenyiraman : string
        intervalHari : integer
        hariTerakhirDisiram : integer
        jadwalPenyiramanSelanjutnya : integer
    AKHIR STRUKTUR

    maxTanaman = 30
    daftar : array[0..29] of tanaman
    contoh : array[0..4] of tanaman
    temp : tanaman
    jumlah, pilihMenu, contohDataDemo : integer
    i, j, lokasiIO, pilihan, berapaKali, hariIni : integer
    dicari, butuhSiram, countIndoor, countOutdoor : integer
    cariNama, cariLower, namaLower : string

DESKRIPSI:
    MULAI
    jumlah <- 0

    // --- CONTOH DATA ---
    TAMPILKAN "Mau Lihat Contoh? (1 = Ya, 0 = Tidak)"
    INPUT contohDataDemo

    JIKA contohDataDemo == 1 MAKA
        contoh <- [5 data demo awal]
        UNTUK i <- 0 SAMPAI 4 LAKUKAN
            daftar[i] <- contoh[i]
        AKHIR UNTUK
        jumlah <- 5
        TAMPILKAN "Contoh Data"
    JIKA TIDAK
        TAMPILKAN "Data Custom"
    AKHIR JIKA

    // --- MENU UTAMA ---
    ULANGI
        TAMPILKAN "=== SIMPLE PLANT WATERING SCHEDULE ==="
        TAMPILKAN "1. Tambah Tanaman"
        TAMPILKAN "2. Tampilkan Semua List Tanaman"
        TAMPILKAN "3. Jadwal Penyiraman Terdekat"
        TAMPILKAN "4. Cari Tanaman"
        TAMPILKAN "5. Rekap Status Penyiraman Hari Ini"
        TAMPILKAN "6. Keluar Program"
        INPUT pilihMenu

        // === TAMBAH TANAMAN ===
        JIKA pilihMenu == 1 MAKA
            JIKA jumlah >= maxTanaman MAKA
                TAMPILKAN "Kapasitas penuh!"
            JIKA TIDAK
                i <- jumlah
                daftar[i].idTanaman <- 101 + i

                ULANGI
                    TAMPILKAN "Nama tanaman: "
                    INPUT daftar[i].namaTanaman
                SAMPAI panjang(daftar[i].namaTanaman) > 0

                ULANGI
                    TAMPILKAN "Lokasi (1 = Indoor, 2 = Outdoor): "
                    INPUT lokasiIO
                SAMPAI lokasiIO == 1 ATAU lokasiIO == 2

                JIKA lokasiIO == 1 MAKA
                    daftar[i].lokasiPenanaman <- "Indoor"
                    ULANGI
                        TAMPILKAN "Pilih jadwal Indoor (1/2/3): "
                        INPUT pilihan
                    SAMPAI pilihan >= 1 DAN pilihan <= 3

                    JIKA pilihan == 1 MAKA
                        daftar[i].jadwalPenyiraman <- "1 kali dalam seminggu"
                        daftar[i].intervalHari <- 7
                    JIKA TIDAK, JIKA pilihan == 2 MAKA
                        daftar[i].jadwalPenyiraman <- "1 kali dalam dua minggu"
                        daftar[i].intervalHari <- 14
                    JIKA TIDAK
                        ULANGI
                            TAMPILKAN "Berapa kali dalam seminggu? (1-2): "
                            INPUT berapaKali
                        SAMPAI berapaKali >= 1 DAN berapaKali <= 2
                        daftar[i].jadwalPenyiraman <- berapaKali + " kali dalam seminggu"
                        daftar[i].intervalHari <- JIKA berapaKali == 2 MAKA 3 JIKA TIDAK 7
                    AKHIR JIKA
                JIKA TIDAK
                    daftar[i].lokasiPenanaman <- "Outdoor"
                    ULANGI
                        TAMPILKAN "Pilih jadwal Outdoor (1/2): "
                        INPUT pilihan
                    SAMPAI pilihan == 1 ATAU pilihan == 2

                    JIKA pilihan == 1 MAKA
                        daftar[i].jadwalPenyiraman <- "7 kali seminggu (1x sehari)"
                    JIKA TIDAK
                        daftar[i].jadwalPenyiraman <- "14 kali seminggu (2x sehari)"
                    AKHIR JIKA
                    daftar[i].intervalHari <- 1
                AKHIR JIKA

                ULANGI
                    TAMPILKAN "Disiram terakhir pada hari ke-berapa? "
                    INPUT daftar[i].hariTerakhirDisiram
                SAMPAI daftar[i].hariTerakhirDisiram >= 1

                daftar[i].jadwalPenyiramanSelanjutnya <- daftar[i].hariTerakhirDisiram + daftar[i].intervalHari
                jumlah <- jumlah + 1
                TAMPILKAN "Tanaman berhasil ditambahkan!"
            AKHIR JIKA

        // === TAMPILKAN SEMUA TANAMAN ===
        JIKA TIDAK, JIKA pilihMenu == 2 MAKA
            JIKA jumlah == 0 MAKA
                TAMPILKAN "Belum ada data tanaman tersimpan."
            JIKA TIDAK
                UNTUK i <- 0 SAMPAI jumlah - 1 LAKUKAN
                    TAMPILKAN daftar[i].idTanaman, daftar[i].namaTanaman, daftar[i].lokasiPenanaman, 
                              daftar[i].jadwalPenyiraman, daftar[i].hariTerakhirDisiram, daftar[i].jadwalPenyiramanSelanjutnya
                AKHIR UNTUK
            AKHIR JIKA

        // JADWAL TERDEKAT ===
        JIKA TIDAK, JIKA pilihMenu == 3 MAKA
            JIKA jumlah == 0 MAKA
                TAMPILKAN "Tidak ada data untuk diurutkan."
            JIKA TIDAK
                UNTUK i <- 0 SAMPAI jumlah - 2 LAKUKAN
                    UNTUK j <- 0 SAMPAI jumlah - i - 2 LAKUKAN
                        JIKA daftar[j].jadwalPenyiramanSelanjutnya > daftar[j + 1].jadwalPenyiramanSelanjutnya MAKA
                            temp <- daftar[j]
                            daftar[j] <- daftar[j + 1]
                            daftar[j + 1] <- temp
                        AKHIR JIKA
                    AKHIR UNTUK
                AKHIR UNTUK

                TAMPILKAN "Data Diurutkan Dari Jadwal Terdekat:"
                UNTUK i <- 0 SAMPAI jumlah - 1 LAKUKAN
                    TAMPILKAN daftar[i].idTanaman, daftar[i].namaTanaman, daftar[i].lokasiPenanaman, 
                              daftar[i].jadwalPenyiraman, daftar[i].hariTerakhirDisiram, daftar[i].jadwalPenyiramanSelanjutnya
                AKHIR UNTUK
            AKHIR JIKA

        // === CARI TANAMAN ===
        JIKA TIDAK, JIKA pilihMenu == 4 MAKA
            JIKA jumlah == 0 MAKA
                TAMPILKAN "Tidak ada tanaman untuk dicari."
            JIKA TIDAK
                TAMPILKAN "Masukkan nama tanaman yang dicari: "
                INPUT cariNama
                cariLower <- ubahKeHurufKecil(cariNama)
                dicari <- 0

                UNTUK i <- 0 SAMPAI jumlah - 1 LAKUKAN
                    namaLower <- ubahKeHurufKecil(daftar[i].namaTanaman)
                    JIKA namaLower MENGANDUNG cariLower MAKA
                        TAMPILKAN daftar[i].idTanaman, daftar[i].namaTanaman, daftar[i].lokasiPenanaman, daftar[i].jadwalPenyiramanSelanjutnya
                        dicari <- 1
                    AKHIR JIKA
                AKHIR UNTUK

                JIKA dicari == 0 MAKA
                    TAMPILKAN "Tanaman tidak ditemukan."
                AKHIR JIKA
            AKHIR JIKA

        // === REKAP PENANAMAN HARI INI ===
        JIKA TIDAK, JIKA pilihMenu == 5 MAKA
            JIKA jumlah == 0 MAKA
                TAMPILKAN "Belum ada tanaman untuk diproses."
            JIKA TIDAK
                ULANGI
                    TAMPILKAN "Masukkan Posisi Hari Sekarang: "
                    INPUT hariIni
                SAMPAI hariIni >= 1

                butuhSiram <- 0
                countIndoor <- 0
                countOutdoor <- 0

                UNTUK i <- 0 SAMPAI jumlah - 1 LAKUKAN
                    JIKA daftar[i].lokasiPenanaman == "Indoor" MAKA
                        countIndoor <- countIndoor + 1
                    JIKA TIDAK
                        countOutdoor <- countOutdoor + 1
                    AKHIR JIKA

                    JIKA daftar[i].jadwalPenyiramanSelanjutnya <= hariIni MAKA
                        TAMPILKAN "Wajib Disiram:", daftar[i].namaTanaman, daftar[i].lokasiPenanaman, daftar[i].jadwalPenyiramanSelanjutnya
                        butuhSiram <- butuhSiram + 1
                    AKHIR JIKA
                AKHIR UNTUK

                TAMPILKAN "Total Tanaman:", jumlah
                TAMPILKAN "Tanaman Indoor:", countIndoor
                TAMPILKAN "Tanaman Outdoor:", countOutdoor
                TAMPILKAN "Jadwal Terlewat:", butuhSiram
            AKHIR JIKA

        // === KELUAR ===
        JIKA TIDAK, JIKA pilihMenu == 6 MAKA
            TAMPILKAN "Terima kasih telah menggunakan program!"

        // === INPUT MENU SALAH ===
        JIKA TIDAK
            TAMPILKAN "Pilihan tidak valid! Masukkan angka 1 sampai 6."
        AKHIR JIKA

    SAMPAI pilihMenu == 6
    SELESAI
```
## Rancangan struct
Data tanaman disimpan dengan tipe data `struct tanaman` berbentuk array statis berkapasitas maksimal 30 elemen (`struct tanaman daftarTanaman[30];`).
```c
#define maxTanaman 30

struct tanaman {
    int idTanaman;
    char namaTanaman [50];
    char lokasiPenanaman [15];
    char jadwalPenyiraman [50];
    int intervalHari; //jeda berapa hari ke penyiraman selanjutnya
    int hariTerakhirDisiram;
    int jadwalPenyiramanSelanjutnya;
};
```

## Daftar fungsi
| Nama Fungsi | Tugas Fungsi |
| :--- | :--- |
| contohData() | contoh 5 data demo |
| tampilkanSemuaTanaman() | menampilkan semua data |
| tambahTanaman() | menambahkan tanaman ke dalam data |
| jadwalPalingDekat() | sorting jadwal penyiraman paling dekat |
| cariTanaman() | mencari tanaman dari semua data |
| hitungRekapStatus() | Ringkasan semua status tanaman pada hari itu | 
| searchTanpaKapital() | Mencari tanaman tanpa harus memiliki huruf kapital dan kecil yang sama seperti yang diinputkan |

## Kode non final (bisa dijalankan)
``` c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAKS_TANAMAN 30

struct tanaman {
    char namaTanaman[50];
    char lokasiPenanaman[15];
    char jadwalPenanaman[50];
};

void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    int jumlah;
    int status;
    
    do {
        printf("Berapa banyak tanaman (1-%d): ", MAKS_TANAMAN);
        status = scanf("%d", &jumlah);
        bersihkanBuffer();

        if (status != 1 || jumlah < 1 || jumlah > MAKS_TANAMAN) {
            printf("Input tidak valid! Masukkan angka antara 1 sampai %d.\n\n", MAKS_TANAMAN);
        }
    } while (status != 1 || jumlah < 1 || jumlah > MAKS_TANAMAN);

    struct tanaman *daftar = malloc(jumlah * sizeof(struct tanaman));

    if (daftar == NULL) {
        printf("Gagal!\n");
        return 1;
    }

    for (int i = 0; i < jumlah; i++) {
        printf("Nama tanaman ke-%d: ", i + 1);
        fgets(daftar[i].namaTanaman, 50, stdin);

        if (strchr(daftar[i].namaTanaman, '\n') == NULL) {
            bersihkanBuffer();
        } else {
            daftar[i].namaTanaman[strcspn(daftar[i].namaTanaman, "\n")] = '\0';
        }
    }

    for (int i = 0; i < jumlah; i++) {
        int lokasi, pilihan, berapaKali;

        printf("\n========================================\n");
        printf(" \t Penanaman Tanaman: %s\n", daftar[i].namaTanaman);
        printf("========================================\n");

        do {
            printf("Pilih lokasi penanaman\n");
            printf("Indoor = 1 atau Outdoor = 2 : ");
            status = scanf("%d", &lokasi);
            bersihkanBuffer();

            if (status != 1 || (lokasi != 1 && lokasi != 2)) {
                printf("Pilihan tidak valid! Ketik 1 atau 2.\n\n");
            }
        } while (status != 1 || (lokasi != 1 && lokasi != 2));

        if (lokasi == 1) {
            strcpy(daftar[i].lokasiPenanaman, "Indoor");
            
            do {
                printf("\n--- Jadwal Indoor (%s) ---\n", daftar[i].namaTanaman);
                printf("1. Seminggu sekali\n");
                printf("2. Dua minggu sekali\n");
                printf("3. Bebas (Maksimal 2 kali seminggu)\n");
                printf("Pilih jadwal (1/2/3): ");
                status = scanf("%d", &pilihan);
                bersihkanBuffer();

                if (status != 1 || pilihan < 1 || pilihan > 3) {
                    printf("Pilihan tidak tersedia! Masukkan 1, 2, atau 3.\n");
                }
            } while (status != 1 || pilihan < 1 || pilihan > 3);

            if (pilihan == 1) {
                strcpy(daftar[i].jadwalPenanaman, "1 kali dalam seminggu");
            } else if (pilihan == 2) {
                strcpy(daftar[i].jadwalPenanaman, "1 kali dalam dua minggu");
            } else {
                
                do {
                    printf("Mau berapa kali dalam seminggu? (Maksimal 2): ");
                    status = scanf("%d", &berapaKali);
                    bersihkanBuffer();

                    if (status != 1 || berapaKali <= 0) {
                        printf("Input tidak valid! Minimal 1 kali. Silakan input ulang.\n\n");
                    } else if (berapaKali > 2) {
                        printf("Ditolak! Maksimal 2 kali seminggu. Silakan input ulang.\n\n");
                    }
                } while (status != 1 || berapaKali > 2 || berapaKali <= 0);

                sprintf(daftar[i].jadwalPenanaman, "%d kali dalam seminggu", berapaKali);
            }

        } else {
            strcpy(daftar[i].lokasiPenanaman, "Outdoor");

            do {
                printf("\n--- Jadwal Outdoor (%s) ---\n", daftar[i].namaTanaman);
                printf("1. Seminggu 7 kali (1x sehari)\n");
                printf("2. Seminggu 14 kali (2x sehari)\n");
                printf("Pilih jadwal (1/2): ");
                status = scanf("%d", &pilihan);
                bersihkanBuffer();

                if (status != 1 || (pilihan != 1 && pilihan != 2)) {
                    printf("Pilihan tidak tersedia! Masukkan 1 atau 2.\n");
                }
            } while (status != 1 || (pilihan != 1 && pilihan != 2));

            if (pilihan == 1) {
                strcpy(daftar[i].jadwalPenanaman, "7 kali seminggu (1x sehari)");
            } else {
                strcpy(daftar[i].jadwalPenanaman, "14 kali seminggu (2x sehari)");
            }
        }
    }
    
    printf("\n=== JADWAL PENYIRAMAN ===\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%d. %s [%s] -> %s\n", i + 1, daftar[i].namaTanaman, daftar[i].lokasiPenanaman, daftar[i].jadwalPenanaman);
    }

    // bebasin memori dinamis
    free(daftar);
    return 0;
}
```
## Satu kendala dan upaya perbaikannya
Pada awal pemrograman saya menggunakan dynamic array of struct, malloc ,dan banyak deklarasi namun setelah berdiskusi dan didapatkan jawaban bahwa keduanya terlalu rumit jika dipaksakan untuk lanjut ketahap sorting dan searching akhirnya diubahlah menjadi static array of struct dan menambahkan fungsi intervalHari.