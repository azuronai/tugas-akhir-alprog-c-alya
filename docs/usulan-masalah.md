# Usulan Masalah

## Latar Belakang 
Praktik penyamarataan penyiraman tanaman. Hal ini membuat tanaman tidak mendapatkan kebutuhan air yang sesuai dengan kebutuhannya. Tanaman tersebut bisa kekurangan dan kelebihan air. Tanaman yang kelebihan air akan membuat tanah menjadi terlalu lembab sehingga tanaman menjadi busuk ataupun layu dan mengundang pertumbuhan hama dan jamur. Tanaman yang kekurangan air akan mengalami kekeringan dan tanah pun mengering sehingga mengundang semut. Kedua hal ini dapat membuat tanaman mati.

## Target Pengguna
Program ini ditujukan bagi orang orang dengan hobi berkebun skala kecil ataupun pengusaha skala kecil terutama yang memiliki kendala dengan pencatatan tanaman dan penjadwalan penyiraman.

## Bukti Konteks
1. **Wawancara** Narasumber memiliki hobi berkebun, mengalami permasalahan dibagian pencatatan dan penyiraman tanaman karena banyaknya jenis tanaman yang ia tanam.
2. **Pengamatan** Berdasarkan pengamatan terhadap lidah mertua yang ditanam indoor dan outdoor memiliki perbedaan ketika keduanya disiram dengan jadwal sehari 2 kali. Hal ini menghasilkan lidah mertua outdoor tumbuh sehat sedangkan yang indoor layu disertai adanya pertumbuhan hama di daun dan permukaan tanahnya. ketika jadwal penyiraman di ganti menjadi dua seminggu sekali justru lidah mertua outdoor mengundang semut bersarang dan kekeringan sedangkan yang indoor tumbuh sehat.

## Solusi
Masalah yang ada mendorong saya membuat suatu program yang dapat mencatat tanaman, mencari tanaman, menambahkan tanaman, mencatat jadwal penyiraman selanjutnya, merekap seluruh tanaman yang tersedia, dan mengingatkan pengguna untuk menyiram tanaman.

## Batasan
    1. Program hanya menerima input maksimal 30, membuat program tidak cocok bekerja di skala besar.
    2. Belum memiliki penyimpanan permanen, ketika program ditutup semua data akan hilang.
    3. Belum memiliki fitur ubah atau hapus data (*undo*).
    4. Hanya mencakup penyiraman dengan air tanpa pupuk.
    5. Berbasis terminal.

## Rencana Data
Data disimpan menggunakan *array of struct* (`struct tanaman daftarTanaman[30]`) yang mencakup:
    1. 'idTanaman'
    2. 'namaTanaman'
    3. 'lokasiPenanaman' (*indoor* atau *outdoor*)
    4. 'jadwalPenyiraman'
    5. 'intervalHari' (jeda hari terakhir penyiraman dan penyiraman selanjutnya)
    6. 'hariTerakhirDisiram'
    7. 'jadwalPenyiramanSelanjutnya'

## Sorting dan Searching
1. **Sorting** menggunakan *Bubble Sort* untuk mengurutkan jadwal penyiraman terdekat 'jadwalPalingDekat()'
2. **Searching** menggunakan *Linear Search* untuk mencari tanaman pada 'cariTanaman()' yang dikombinasi dengan '<ctype.h>' agar bisa mencari tanaman walaupun dengan penulisan kapital dan huruf kecil yang tidak sesuai