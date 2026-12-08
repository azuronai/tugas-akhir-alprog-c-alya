#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAKS_TANAMAN 30

struct tanaman {
    char namaTanaman[50];
    char lokasiPenanaman[15];
    char jadwalPenanaman[50];
};

void membersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main (){
    int jumlah;
    int status;

    do {
        printf("Berapa Banyak Tanaman yang Mau Di Tanam (1-%d): ", MAKS_TANAMAN);
        status = scanf("%d", &jumlah);
        membersihkanBuffer();

        if (status != 1 || jumlah < 1 || jumlah > MAKS_TANAMAN) {
            printf("Input tidak valid! Masukkan angka antara 1 - %d.\n\n", MAKS_TANAMAN);
        }
    } while (status != 1 || jumlah < 1 || jumlah > MAKS_TANAMAN);
    
    struct tanaman *daftar = malloc(jumlah * sizeof(struct tanaman));

    if (daftar == NULL) {
        printf("Gagal Menyiapkan Ruang!");
        return 1;
     }

    for (int i = 0; i < jumlah; i++) {
        printf("Nama tanaman ke-%d: ", i + 1);
        fgets(daftar[i].namaTanaman, 50, stdin);

        if (strchr(daftar[i].namaTanaman, '\n') == NULL) {
            membersihkanBuffer();
        } else {
            daftar[i].namaTanaman[strcspn(daftar[i].namaTanaman, "\n")] = '\0';
        }
    }
    for (int i = 0; i < jumlah; i++) {
        int lokasi;
        int pilihan;
        int berapaKali;

        printf("\n========================================\n");
        printf("Pengaturan Penanaman: %s\n", daftar[i].namaTanaman);
        printf("========================================\n");

        do {
            printf("Pilih lokasi tanaman\n");
            printf("Indoor = 1 atau Outdoor = 2 : ");
            status = scanf("%d", &lokasi);
            membersihkanBuffer();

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
                membersihkanBuffer();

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
                    printf("Mau berapa kali dalam seminggu? (Maksimal 2): "); //bebas mau berapa kali
                    status = scanf("%d", &berapaKali);
                    membersihkanBuffer();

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
                membersihkanBuffer();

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

    printf("\n=== RINGKASAN JADWAL PENYIRAMAN ===\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%d. %s [%s] -> %s\n", i + 1, daftar[i].namaTanaman, daftar[i].lokasiPenanaman, daftar[i].jadwalPenanaman);
    }

    free(daftar); //bebasin yang dinamis
    return 0;
}