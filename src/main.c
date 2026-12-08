/*#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAKS_TANAMAN 30

int main() {
    int jumlah;
    
    printf("Berapa banyak tanaman (1-%d): ", MAKS_TANAMAN);
    
    if (scanf("%d", &jumlah) != 1 || jumlah < 1 || jumlah > MAKS_TANAMAN) {
        printf("Input tidak valid! Masukkan angka antara 1 sampai %d.\n", MAKS_TANAMAN);
        return 1;
    }
    
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    
    char (*namaTanaman)[50] = malloc(jumlah * sizeof(*namaTanaman)); // harusnya array of struct
    char (*lokasiPenanaman)[15] = malloc(jumlah * sizeof(*lokasiPenanaman));
    char (*jadwalPenanaman)[50] = malloc(jumlah * sizeof(*jadwalPenanaman));

    if (namaTanaman == NULL || lokasiPenanaman == NULL || jadwalPenanaman == NULL) {
        printf("Gagal mengalokasikan memori!\n");
        return 1;
    }
    
    for (int i = 0; i < jumlah; i++) {
        printf("Nama tanaman ke-%d: ", i + 1);
        fgets(namaTanaman[i], 50, stdin);
        
        if (strchr(namaTanaman[i], '\n') == NULL) {
            while ((c = getchar()) != '\n' && c != EOF);
        } else {
            namaTanaman[i][strcspn(namaTanaman[i], "\n")] = '\0';
        }
    }

    for (int i = 0; i < jumlah; i++) {
        int lokasi;
        int pilihan;
        int berapaKali; // penyiraman

        printf("\n========================================\n");
        printf("Pengaturan Penanaman: %s\n", namaTanaman[i]);
        printf("========================================\n");

        do {
            printf("Pilih lokasi penanaman \n" );
            printf("Indoor = 1 atau Outdoor = 2 : ");
            scanf("%d", &lokasi);
            if (lokasi != 1 && lokasi != 2) {
                printf("Pilihan tidak valid! Ketik 1 atau 2.\n");
            }
        } while (lokasi != 1 && lokasi != 2);

        if (lokasi == 1) {
            strcpy(lokasiPenanaman[i], "Indoor");
            
            do {
                printf("\n--- Jadwal Indoor (%s) ---\n", namaTanaman[i]);
                printf("1. Seminggu sekali\n");
                printf("2. Dua minggu sekali\n");
                printf("3. Bebas (Maksimal 2 kali seminggu)\n");
                printf("Pilih jadwal (1/2/3): ");
                scanf("%d", &pilihan);

                if (pilihan < 1 || pilihan > 3) {
                    printf("Pilihan tidak tersedia! Masukkan 1, 2, atau 3.\n");
                }
            } while (pilihan < 1 || pilihan > 3);

            if (pilihan == 1) {
                strcpy(jadwalPenanaman[i], "1 kali dalam seminggu");
            } else if (pilihan == 2) {
                strcpy(jadwalPenanaman[i], "1 kali dalam dua minggu");
            } else if (pilihan == 3) {

                do {
                    printf("Mau berapa kali dalam seminggu? (Maksimal 2): ");
                    scanf("%d", &berapaKali);

                    if (berapaKali > 2) {
                        printf("Ditolak! Maksimal 2 kali seminggu. Silakan input ulang.\n\n");
                    } else if (berapaKali <= 0) {
                        printf("Input tidak valid! Minimal 1 kali. Silakan input ulang.\n\n");
                    }
                } while (berapaKali > 2 || berapaKali <= 0);

                sprintf(jadwalPenanaman[i], "%d kali dalam seminggu", berapaKali);
            }

        } else {
            strcpy(lokasiPenanaman[i], "Outdoor");

            do {
                printf("\n--- Jadwal Outdoor (%s) ---\n", namaTanaman[i]);
                printf("1. Seminggu 7 kali (1x sehari)\n");
                printf("2. Seminggu 14 kali (2x sehari)\n");
                printf("Pilih jadwal (1/2): ");
                scanf("%d", &pilihan);

                if (pilihan != 1 && pilihan != 2) {
                    printf("Pilihan tidak tersedia! Masukkan 1 atau 2.\n");
                }
            } while (pilihan != 1 && pilihan != 2);

            if (pilihan == 1) {
                strcpy(jadwalPenanaman[i], "7 kali seminggu (1x sehari)");
            } else {
                strcpy(jadwalPenanaman[i], "14 kali seminggu (2x sehari)");
            }
        }
    }

    printf("\n=== RINGKASAN JADWAL PENYIRAMAN ===\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%d. %s [%s] -> %s\n", i + 1, namaTanaman[i], lokasiPenanaman[i], jadwalPenanaman[i]);
    }

    // buat bebasin memori dinamis
    free(namaTanaman);
    free(lokasiPenanaman);
    free(jadwalPenanaman);
    return 0;
}*/

#include <stdio.h>

struct tanaman {
    char namaTanaman[50];
    char lokasiPenanaman[2];
};

int main (){
    struct tanaman ke1;

    printf("Nama Tanaman: ");
    scanf("%[^]", ke1.namaTanaman );

    printf("Lokasi Penanaman: ");
    scanf("%[^]", ke1.lokasiPenanaman);

    return 0;
}