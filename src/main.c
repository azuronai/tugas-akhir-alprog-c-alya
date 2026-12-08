#include <stdio.h>
#include <ctype.h>
#include <string.h>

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

void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void contohData(struct tanaman daftar[], int *jumlah);
void tampilkanSemuaTanaman(struct tanaman daftar[], int jumlah);
void tambahTanaman(struct tanaman daftar[], int *jumlah);
void jadwalPalingDekat(struct tanaman daftar[], int jumlah);
void cariTanaman(struct tanaman daftar[], int jumlah);
void hitungRekapStatus(struct tanaman daftar[], int jumlah);

int main (){
    struct tanaman daftar [maxTanaman]; 
    int jumlah = 0; 
    int pilihMenu; 
    int status; 
    int contohDataDemo; //5 data yg sudah tersedia dalam program

    printf("Mau Lihat Contoh?\n");
    printf("1 = Ya, 0 = Tidak (data custom/isi sendiri)\n");

    if(scanf("%d", &contohDataDemo) == 1 && contohDataDemo == 1){
        contohData(daftar, &jumlah);
        printf("Contoh Data \n");
    } else {
        printf("Data Custom\n");
    }

    bersihkanBuffer();

    do {
            printf("\n===================================================\n");
            printf(" \t SIMPLE PLANT WATERING SCHEDULE \t \n"); 
            printf("===================================================\n");
            printf("1. Tambah Tanaman\n");
            printf("2. Tampilkan Semua List Tanaman\n");
            printf("3. Jadwal Penyiraman Terdekat\n");
            printf("4. Cari Tanaman\n");
            printf("5. Rekap Status Penyiraman Hari Ini\n");
            printf("6. Keluar Program\n");
            printf("===================================================\n");
            printf("Pilih menu (1-6): ");

            status = scanf("%d", &pilihMenu);
            bersihkanBuffer();

            if (status != 1 || pilihMenu < 1 || pilihMenu > 6) {
                printf("[!] Pilihan tidak valid! Masukkan angka 1 sampai 6.\n");
                continue;
            }

            switch (pilihMenu) {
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
                    hitungRekapStatus(daftar, jumlah);
                    break;
                case 6:
                    printf("\nArigathanks Gozaimuch (Terima kasih) :3 \n");
                    printf("Telah Menggunakan Simple Plant Watering Schedule!\n");
                    break;
            }
        } while (pilihMenu != 6);

        return 0;

    }

void contohData (struct tanaman daftar[], int *jumlah){
    struct tanaman contoh[5] = {
        {101, "Semanggi", "Indoor", "1 kali dalam seminggu", 7, 1, 8},
        {102, "Monstera", "Indoor", "2 kali dalam seminggu", 3, 2, 5},
        {103, "Semangka", "Outdoor", "7 kali seminggu (1x sehari)", 1, 4, 5},
        {104, "Lidah Mertua", "Indoor", "1 kali dalam dua minggu", 14, 1, 15},
        {105, "Tomat Ceri", "Outdoor", "14 kali seminggu (2x sehari)", 1, 3, 4}
    };

    for (int i = 0; i < 5; i++) {
        daftar[i] = contoh[i];
    }
    *jumlah = 5;
}

void tambahTanaman (struct tanaman daftar[], int *jumlah){
    if (*jumlah >= maxTanaman) {
        printf("\n[!] Kapasitas penuh (Maksimal %d tanaman)!\n", maxTanaman);
        return;
    }

    int i = *jumlah;
    daftar[i].idTanaman = 101 + i;

    printf("\n========================================\n");
    printf("  TAMBAH TANAMAN BARU (ID: %d)\n", daftar[i].idTanaman);
    printf("========================================\n");

    do{
        printf("Nama tanaman: ");
        fgets(daftar[i].namaTanaman, 50, stdin);
        if (strchr(daftar[i].namaTanaman, '\n') == NULL) {
            bersihkanBuffer();
        } else {
            daftar[i].namaTanaman[strcspn(daftar[i].namaTanaman, "\n")] = '\0';
        }
        if(strlen(daftar[i].namaTanaman) == 0){
            printf("[!] Nama Tanaman Tidak Boleh Kosong!\n");
        }
    } while (strlen(daftar[i].namaTanaman) == 0);

    int lokasiPenanamanIO;
    int pilihan;
    int berapaKali;
    int status;

    do {
        printf("Lokasi Penanaman (Indoor = 1 atau Outdoor = 2): ");
        status = scanf("%d", &lokasiPenanamanIO);
        bersihkanBuffer();

        if (status != 1 || (lokasiPenanamanIO != 1 && lokasiPenanamanIO != 2)) {
            printf("Pilihan tidak valid! Pilih 1 atau 2.\n\n");
        }
    } while (status != 1 || (lokasiPenanamanIO != 1 && lokasiPenanamanIO != 2));

    if (lokasiPenanamanIO == 1) {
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
                printf("Maaf Pilihan Jadwal Penyiraman Tidak Tersedia Masukkan 1, 2, atau 3.\n");
            }
        } while (status != 1 || pilihan < 1 || pilihan > 3);

        if (pilihan == 1) {
            strcpy(daftar[i].jadwalPenyiraman, "1 kali dalam seminggu");
            daftar[i].intervalHari = 7;
        } else if (pilihan == 2) {
            strcpy(daftar[i].jadwalPenyiraman, "1 kali dalam dua minggu");
            daftar[i].intervalHari = 14;
        } else {
            do {
                printf("Mau berapa kali dalam seminggu? (Maksimal 2): ");
                status = scanf("%d", &berapaKali);
                bersihkanBuffer();

                if (status != 1 || berapaKali <= 0) {
                    printf("Minimal Penyiraman 1 kali dalam Seminggu. Silakan input ulang.\n\n");
                } else if (berapaKali > 2) {
                    printf("Maksimal Penyiraman 2 kali seminggu. Silakan input ulang.\n\n");
                }
            } while (status != 1 || berapaKali > 2 || berapaKali <= 0);

            sprintf(daftar[i].jadwalPenyiraman, "%d kali dalam seminggu", berapaKali);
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
            bersihkanBuffer();

            if (status != 1 || (pilihan != 1 && pilihan != 2)) {
                printf("Pilihan tidak tersedia! Masukkan 1 atau 2.\n");
            }
        } while (status != 1 || (pilihan != 1 && pilihan != 2));

        if (pilihan == 1) {
            strcpy(daftar[i].jadwalPenyiraman, "7 kali seminggu (1x sehari)");
            daftar[i].intervalHari = 1;
        } else {
            strcpy(daftar[i].jadwalPenyiraman, "14 kali seminggu (2x sehari)");
            daftar[i].intervalHari = 1;
        }
    }

    do {
    printf("Disiram terakhir pada Hari ke-berapa? ");
    status = scanf("%d", &daftar[i].hariTerakhirDisiram);
    bersihkanBuffer();
        if(status != 1 || daftar[i].hariTerakhirDisiram < 1){
            printf("DATA TIDAK VALID! masukan angka hari minimal 1\n");
        }
    } while (status != 1 || daftar[i].hariTerakhirDisiram < 1);
    
    daftar[i].jadwalPenyiramanSelanjutnya = daftar[i].hariTerakhirDisiram + daftar[i].intervalHari;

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
               daftar[i].jadwalPenyiraman, daftar[i].hariTerakhirDisiram, daftar[i].jadwalPenyiramanSelanjutnya);
    }
    printf("---------------------------------------------------------------------------------------------------\n");
}

void jadwalPalingDekat(struct tanaman daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Tidak ada data untuk diurutkan.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (daftar[j].jadwalPenyiramanSelanjutnya > daftar[j + 1].jadwalPenyiramanSelanjutnya) {
                struct tanaman temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }

    printf("\nData Diurutkan Dari Jadwal Penyiraman Terdekat!\n");
    tampilkanSemuaTanaman(daftar, jumlah);
}

void searchTanpaKapital(char *dest, const char *src){
    int i = 0;
    while(src[i]){
        dest[i] = tolower ((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

void cariTanaman(struct tanaman daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Tidak ada tanaman untuk dicari.\n");
        return;
    }

    char cariNama[50];
    char cariLower[50];
    char namaLower[50];

    printf("\nMasukkan nama tanaman yang dicari: ");
    fgets(cariNama, sizeof(cariNama), stdin);
    cariNama[strcspn(cariNama, "\n")] = '\0';

    searchTanpaKapital(cariLower, cariNama);

    int dicari = 0;
    for (int i = 0; i < jumlah; i++) {
        searchTanpaKapital(namaLower, daftar[i].namaTanaman);

        if (strstr(namaLower, cariLower) != NULL) { 
            if (!dicari) {
                printf("\nHasil Pencarian Tanaman:\n");
                printf("-----------------------------------------------------------------------------------------\n");
            }
            printf("| ID: %-3d | Nama: %-15s | Lokasi: %-7s | Selanjutnya: Hari Ke-%-2d |\n",
                   daftar[i].idTanaman, daftar[i].namaTanaman, daftar[i].lokasiPenanaman, daftar[i].jadwalPenyiramanSelanjutnya);
            dicari = 1;
        }
    }

    if (!dicari) {
        printf("[!] Tanaman dengan nama '%s' tidak ditemukan.\n", cariNama);
    } else {
        printf("-----------------------------------------------------------------------------------------\n");
    }
}

void hitungRekapStatus(struct tanaman daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada tanaman, masukan tanaman untuk diproses.\n");
        return;
    }

    int hariIni;
    int status;

    do{
        printf("\nMasukkan Posisi Hari Sekarang (misal Hari Ke-5): ");
        status = scanf("%d", &hariIni);
        bersihkanBuffer();
    
        if (status != 1 || hariIni < 1){
            printf("[!] INPUT TIDAK VALID! Masukan angka hari minimal 1 \n");
        }
    } while (status != 1 || hariIni < 1);

    int butuhSiram = 0;
    int countIndoor = 0;
    int countOutdoor = 0;

    printf("\n=========================================\n");
    printf("   REKAP PENYIRAMAN HARI KE-%d\n", hariIni);
    printf("=========================================\n");

    for (int i = 0; i < jumlah; i++) {
        if (strcmp(daftar[i].lokasiPenanaman, "Indoor") == 0) countIndoor++;
        else countOutdoor++;

        if (daftar[i].jadwalPenyiramanSelanjutnya <= hariIni) {
            printf("  [!] Wajib Disiram : %-15s (%-7s) - Jadwal: Hari Ke-%d\n", 
                   daftar[i].namaTanaman, daftar[i].lokasiPenanaman, daftar[i].jadwalPenyiramanSelanjutnya);
            butuhSiram++;
        }
    }

    printf("\nDAFTAR PENANAMAN HARI INI:\n");
    printf("- Total Tanaman tersimpan : %d\n", jumlah);
    printf("- Tanaman Indoor          : %d\n", countIndoor);
    printf("- Tanaman Outdoor         : %d\n", countOutdoor);
    printf("- Jadwal Penyiraman yang Terlewat  : %d tanaman\n", butuhSiram);
}