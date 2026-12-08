#include <stdio.h>
#include <string.h>

#define maxTanaman 30

struct tanaman {
    int idTanaman;
    char namaTanaman[50];
    char lokasiPenanaman[15];
    char jadwalPenanaman[50];
    int intervalHari;
    int hariTerakhir;
    int jadwalBerikutnya;
};

void membersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void contohData(struct tanaman daftar[], int *jumlah);
void tampilkanSemuaTanaman(struct tanaman daftar[], int jumlah);
void tambahTanaman(struct tanaman daftar[], int *jumlah);
void jadwalPalingDekat(struct tanaman daftar[], int jumlah);
void cariTanaman(struct tanaman daftar[], int jumlah);
void rekapStatus(struct tanaman daftar[], int jumlah);

int main (){
    struct tanaman daftar [maxTanaman];
    int jumlah = 0;
    int status;
    int pilihan;

    contohData(daftar, &jumlah);

    do {
        printf("\n===================================================\n");
        printf(" \t SIMPLE PLANT WATERING SCHEDULE \t \n");
        printf("===================================================\n");
        printf("1. Tambah Data Tanaman Baru\n");
        printf("2. Tampilkan Semua Data Tanaman\n");
        printf("3. Urutkan Jadwal Penyiraman Terdekat (Sorting)\n");
        printf("4. Cari Tanaman Berdasarkan Nama (Searching)\n");
        printf("5. Rekap Status Penyiraman Hari Ini\n");
        printf("6. Keluar Program\n");
        printf("===================================================\n");
        printf("Pilih menu (1-6): ");

        status = scanf("%d", &pilihan);
        membersihkanBuffer();

        if (status != 1 || pilihan < 1 || pilihan > 6) {
            printf("[!] Pilihan tidak valid! Masukkan angka 1 sampai 6.\n");
            continue;
        }

        switch (pilihan) {
            case 1:
                tambahTanaman(daftar, &jumlah);
                break;
            case 2:
                tampilkanSemuaTanaman(daftar, jumlah);
                break;
            case 3:
                jadwalPalingDekat(daftar, jumlah);
                break;
            case 4:
                cariTanaman(daftar, jumlah);
                break;
            case 5:
                rekapStatus(daftar, jumlah);
                break;
            case 6:
                printf("\nTerima kasih telah menggunakan Simple Plant Watering Schedule!\n");
                break;
        }
    } while (pilihan != 6);

    return 0;
}
    
void contohData(struct tanaman daftar[], int *jumlah){
   struct tanaman contoh[5] = {
        {101, "Sirih Gading", "Indoor", "1 kali dalam seminggu", 7, 1, 8},
        {102, "Monstera", "Indoor", "2 kali dalam seminggu", 3, 2, 5},
        {103, "Mawar Putih", "Outdoor", "7 kali seminggu (1x sehari)", 1, 4, 5},
        {104, "Lily", "Indoor", "1 kali dalam dua minggu", 14, 1, 15},
        {105, "Tomat Ceri", "Outdoor", "14 kali seminggu (2x sehari)", 1, 3, 4}
    };

    for (int i = 0; i < 5; i++) {
        daftar[i] = contoh[i];
    }
    *jumlah = 5; 
}

void tambahTanaman (struct tanaman daftar[], int *jumlah) {
    if (*jumlah >= maxTanaman) {
        printf("\n[!] Kapasitas data penuh (Maksimal %d tanaman)!\n", maxTanaman);
        return;
    }

    int i = *jumlah;
    daftar[i].idTanaman = 101 + i;

    printf("\n========================================\n");
    printf("  TAMBAH TANAMAN BARU (ID: %d)\n", daftar[i].idTanaman);
    printf("========================================\n");

    printf("Nama tanaman: ");
    fgets(daftar[i].namaTanaman, 50, stdin);
    if (strchr(daftar[i].namaTanaman, '\n') == NULL) {
        membersihkanBuffer();
    } else {
        daftar[i].namaTanaman[strcspn(daftar[i].namaTanaman, "\n")] = '\0';
    }

    int lokasi;
    int pilihan;
    int berapaKali;
    int status;

    do {
        printf("Pilih lokasi tanaman (Indoor = 1 atau Outdoor = 2): ");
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
            daftar[i].intervalHari = 7;
        } else if (pilihan == 2) {
            strcpy(daftar[i].jadwalPenanaman, "1 kali dalam dua minggu");
            daftar[i].intervalHari = 14;
        } else {
            do {
                printf("Mau berapa kali dalam seminggu? (Maksimal 2): ");
                status = scanf("%d", &berapaKali);
                membersihkanBuffer();

                if (status != 1 || berapaKali <= 0) {
                    printf("Input tidak valid! Minimal 1 kali. Silakan input ulang.\n\n");
                } else if (berapaKali > 2) {
                    printf("Ditolak! Maksimal 2 kali seminggu. Silakan input ulang.\n\n");
                }
            } while (status != 1 || berapaKali > 2 || berapaKali <= 0);

            sprintf(daftar[i].jadwalPenanaman, "%d kali dalam seminggu", berapaKali);
            daftar[i].intervalHari = (berapaKali == 2) ? 3 : 7;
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
            daftar[i].intervalHari = 1;
        } else {
            strcpy(daftar[i].jadwalPenanaman, "14 kali seminggu (2x sehari)");
            daftar[i].intervalHari = 1;
        }
    }

    printf("Disiram terakhir pada Hari ke-berapa? ");
    scanf("%d", &daftar[i].hariTerakhir);
    membersihkanBuffer();

    daftar[i].jadwalBerikutnya = daftar[i].hariTerakhir + daftar[i].intervalHari;

    (*jumlah)++;
    printf("\n[✓] Tanaman '%s' berhasil ditambahkan!\n", daftar[i].namaTanaman);
}

void tampilkanSemuaTanaman(struct tanaman daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data tanaman tersimpan.\n");
        return;
    }

    printf("\n---------------------------------------------------------------------------------------------------\n");
    printf("| %-4s | %-16s | %-8s | %-30s | %-9s | %-11s |\n", 
           "ID", "Nama Tanaman", "Lokasi", "Keterangan Jadwal", "Terakhir", "Selanjutnya");
    printf("---------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        printf("| %-4d | %-16s | %-8s | %-30s | Hari Ke-%-2d | Hari Ke-%-2d |\n",
               daftar[i].idTanaman, daftar[i].namaTanaman, daftar[i].lokasiPenanaman, 
               daftar[i].jadwalPenanaman, daftar[i].hariTerakhir, daftar[i].jadwalBerikutnya);
    }
    printf("---------------------------------------------------------------------------------------------------\n");
}

void jadwalPalingDekat (struct tanaman *daftar, int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Tidak ada data untuk diurutkan.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (daftar[j].jadwalBerikutnya > daftar[j + 1].jadwalBerikutnya) {
                struct tanaman temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }

    printf("\n[✓] Data berhasil diurutkan dari Jadwal Penyiraman Terdekat!\n");
    tampilkanSemuaTanaman(daftar, jumlah);
}

void cariTanaman(struct tanaman *daftar, int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Tidak ada data untuk dicari.\n");
        return;
    }

    char cariNama[50];
    printf("\nMasukkan nama tanaman yang dicari: ");
    fgets(cariNama, sizeof(cariNama), stdin);
    cariNama[strcspn(cariNama, "\n")] = '\0';

    int ditemukan = 0;
    for (int i = 0; i < jumlah; i++) {
        if (strstr(daftar[i].namaTanaman, cariNama) != NULL) {
            if (!ditemukan) {
                printf("\n[✓] Hasil Pencarian Tanaman:\n");
                printf("-----------------------------------------------------------------------------------------\n");
            }
            printf("| ID: %-3d | Nama: %-15s | Lokasi: %-7s | Selanjutnya: Hari Ke-%-2d |\n",
                   daftar[i].idTanaman, daftar[i].namaTanaman, daftar[i].lokasiPenanaman, daftar[i].jadwalBerikutnya);
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("[!] Tanaman '%s' tidak ditemukan.\n", cariNama);
    } else {
        printf("-----------------------------------------------------------------------------------------\n");
    }
}

void rekapStatus(struct tanaman daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data.\n");
        return;
    }

    int hariIni;
    printf("\nMasukkan Posisi Hari Sekarang (misal Hari Ke-5): ");
    scanf("%d", &hariIni);
    membersihkanBuffer();

    int butuhSiram = 0;
    int countIndoor = 0, countOutdoor = 0;

    printf("\n=========================================\n");
    printf("   REKAP PENYIRAMAN HARI KE-%d\n", hariIni);
    printf("=========================================\n");

    for (int i = 0; i < jumlah; i++) {
        if (strcmp(daftar[i].lokasiPenanaman, "Indoor") == 0) countIndoor++;
        else countOutdoor++;

        if (daftar[i].jadwalBerikutnya <= hariIni) {
            printf("  [!] Wajib Disiram : %-15s (%-7s) - Jadwal: Hari Ke-%d\n", 
                   daftar[i].namaTanaman, daftar[i].lokasiPenanaman, daftar[i].jadwalBerikutnya);
            butuhSiram++;
        }
    }

    printf("\nStatistik Tanaman:\n");
    printf("- Total Tanaman tersimpan : %d\n", jumlah);
    printf("- Tanaman Indoor          : %d\n", countIndoor);
    printf("- Tanaman Outdoor         : %d\n", countOutdoor);
    printf("- Tanaman Wajib Disiram   : %d tanaman\n", butuhSiram);
}