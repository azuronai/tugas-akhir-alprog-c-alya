#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TANAMAN 5

int main (){
    int jumlah; // jumlah tanaman yang mau di tanamam

    printf("Mau nanam berapa tanaman? Antara (1-%d): ", MAX_TANAMAN);

    if(scanf("%d", &jumlah) != 1 || jumlah < 1 || jumlah > MAX_TANAMAN){
        printf("INPUT TIDAK VALID! Masukan angka 1 sampai %d\n", MAX_TANAMAN);
        return 1;
    }
}