# Laporan 

## Analisis Masalah, Bukti, Solusi, dan Batasan

### Analisis Masalah
Praktik penyamarataan penyiraman tanaman. Hal ini membuat tanaman tidak mendapatkan kebutuhan air yang sesuai dengan kebutuhannya. Tanaman tersebut bisa kekurangan dan kelebihan air. Tanaman yang kelebihan air akan membuat tanah menjadi terlalu lembab sehingga tanaman menjadi busuk ataupun layu dan mengundang pertumbuhan hama dan jamur. Tanaman yang kekurangan air akan mengalami kekeringan dan tanah pun mengering sehingga mengundang semut. Kedua hal ini dapat membuat tanaman mati.

### Bukti
1. **Wawancara** Narasumber memiliki hobi berkebun, mengalami permasalahan dibagian pencatatan dan penyiraman tanaman karena banyaknya jenis tanaman yang ia tanam.
2. **Pengamatan** Berdasarkan pengamatan terhadap lidah mertua yang ditanam indoor dan outdoor memiliki perbedaan ketika keduanya disiram dengan jadwal sehari 2 kali. Hal ini menghasilkan lidah mertua outdoor tumbuh sehat sedangkan yang indoor layu disertai adanya pertumbuhan hama di daun dan permukaan tanahnya. ketika jadwal penyiraman di ganti menjadi dua seminggu sekali justru lidah mertua outdoor mengundang semut bersarang dan kekeringan sedangkan yang indoor tumbuh sehat.

### Solusi
Masalah yang ada mendorong saya membuat suatu program yang dapat mencatat tanaman, mencari tanaman, menambahkan tanaman, mencatat jadwal penyiraman selanjutnya, merekap seluruh tanaman yang tersedia, dan mengingatkan pengguna untuk menyiram tanaman.

### Batasan
    1. Program hanya menerima input maksimal 30, membuat program tidak cocok bekerja di skala besar.
    2. Belum memiliki penyimpanan permanen, ketika program ditutup semua data akan hilang.
    3. Belum memiliki fitur ubah atau hapus data (*undo*).
    4. Hanya mencakup penyiraman dengan air tanpa pupuk.
    5. Berbasis terminal.

## Algoritma (Pseudocode)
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

## Rancangan struct (Data)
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
