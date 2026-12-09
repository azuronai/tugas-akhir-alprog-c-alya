# Rancangan dan Progres

## flowchart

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