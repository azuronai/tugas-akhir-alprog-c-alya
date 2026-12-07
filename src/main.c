#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TANAMAN 5// testing dulu

int main (){
    int jumlah; // jumlah tanaman yang mau di tanamam

    printf("Mau nanam berapa tanaman? Antara (1-%d): ", MAX_TANAMAN);

    if(scanf("%d", &jumlah) != 1 || jumlah < 1 || jumlah > MAX_TANAMAN){
        printf("INPUT TIDAK VALID! Masukan angka 1 sampai %d\n", MAX_TANAMAN);
        return 1;
    }

int c;
while ((c = getchar()) != '\n' && c != EOF);

char (*tanaman) [50] = malloc(jumlah * sizeof(*tanaman));
if(tanaman == NULL) {
    printf("Gagal\n");
    return 1;
}

for (int i = 0; i < jumlah; i++){
    printf("Nama Tanaman ke-%d: ", i + 1);
    fgets(tanaman[i], 50, stdin);

    if (strchr(tanaman[i], '\n') == NULL) {
        while ((c = getchar()) != '\n' && c != EOF);
    } else {
        tanaman [i][strcspn(tanaman[i], "\n")] = '\0';
    }
}

printf("\n=== Daftar Tanaman ===\n");
for (int i = 0; i < jumlah; i++) {
    printf("%d. %s\n", i + 1, tanaman[i]);
}

free(tanaman);
return 0;
}