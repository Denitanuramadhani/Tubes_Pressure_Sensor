#include <stdio.h>
#include <string.h>
#include "sensor.h"

#define UKURAN_BARIS 100   /* tempat menampung satu baris ketikan angka/jenis */

/* Baca SATU baris penuh dari keyboard ke baris[], tanpa karakter Enter.
   baris: output. ukuran: input, ukuran baris[] termasuk '\0'.
   Enter kosong menghasilkan string kosong "", sehingga bisa ditolak.
   Jika ketikan lebih panjang dari ukuran, sisanya dibuang agar tidak
   terbaca di pertanyaan berikutnya. Jika input habis (EOF), baris kosong. */
static void bacaBaris(char baris[], int ukuran)
{
    size_t panjang;
    int c;

    if (fgets(baris, ukuran, stdin) == NULL) {
        baris[0] = '\0';   /* input habis: isi baris tidak terjamin, kosongkan */
        return;
    }

    panjang = strlen(baris);
    if (panjang > 0 && baris[panjang - 1] == '\n') {
        baris[panjang - 1] = '\0';   /* buang Enter di ujung */
    } else {
        do {
            c = getchar();   /* baris terlalu panjang: buang sisanya */
        } while (c != '\n' && c != EOF);
    }
}

/* Baca jumlah maksimal sensor, ulangi sampai 1..MAX_SENSOR.
   Return: jumlah sensor yang valid.
   hasil dicek lebih dulu: jika sscanf gagal (kosong/bukan angka), n belum
   terisi dan tidak boleh dibandingkan. */
int bacaJumlahSensor(void)
{
    char baris[UKURAN_BARIS];
    int n = 0;
    int hasil;   /* hasil sscanf: 1 jika angka berhasil dibaca */
    int valid;

    do {
        printf("Jumlah sensor (1-%d): ", MAX_SENSOR);
        bacaBaris(baris, UKURAN_BARIS);
        hasil = sscanf(baris, "%d", &n);

        valid = (hasil == 1 && n >= 1 && n <= MAX_SENSOR);
        if (!valid) {
            printf("Jumlah sensor tidak valid! Masukkan jumlah sensor antara 1 sampai %d\n", MAX_SENSOR);
        }
    } while (!valid);

    return n;
}

/* Isi kode dengan "P" + nomor urut 2 digit, mis. 4 -> "P04".
   urutan: input. kode: output (minimal 4 karakter dengan '\0'). */
void buatKode(int urutan, char kode[])
{
    sprintf(kode, "P%02d", urutan);
}

/* Cek data sensor, semua parameter input.
   Return: 1 jika nama tidak kosong, jenis '1'/'2'/'3', nilai > 0, batas > 0;
   selain itu 0. */
int validasiSensor(char nama[], char jenis, double nilai, double batas)
{
    if (strlen(nama) == 0) {
        return 0;   /* nama kosong */
    }
    if (jenis != '1' && jenis != '2' && jenis != '3') {
        return 0;   /* jenis tidak valid */
    }
    if (nilai <= 0) {
        return 0;   /* nilai tidak valid */
    }
    if (batas <= 0) {
        return 0;   /* batas tidak valid */
    }
    return 1;
}

/* Baca satu sensor baru, simpan ke data[jumlah], lalu hitung lewat hitungSensor.
   data: input-output (diisi). jumlah: input, sensor yang sudah ada.
   Return: jumlah + 1. Pemanggil menjamin jumlah < MAX_SENSOR.
   Input ditampung di variabel sementara agar data tidak valid
   tidak masuk ke array. */
int tambahSensor(Sensor data[], int jumlah)
{
    char kode[10];
    char nama[51];
    char baris[UKURAN_BARIS];   /* penampung ketikan jenis, nilai, batas */
    char jenis;
    double nilai;
    double batas;
    int valid;

    buatKode(jumlah + 1, kode);

    printf("Masukan data penggunaan alat berikut:\n");
    do {
        printf("Kode Sensor : %s\n", kode);

        printf("Nama Sensor : ");
        bacaBaris(nama, 51);   /* maks 50 karakter; Enter kosong = nama kosong, ditolak validasiSensor */

        printf("Jenis Sensor (1, 2 atau 3) : ");
        bacaBaris(baris, UKURAN_BARIS);
        jenis = baris[0];   /* baris kosong menghasilkan '\0', ditolak validasiSensor */

        printf("Nilai Sensor : ");
        bacaBaris(baris, UKURAN_BARIS);
        if (sscanf(baris, "%lf", &nilai) != 1) {
            nilai = 0;   /* kosong/bukan angka: dianggap 0 agar ditolak validasiSensor */
        }

        printf("Batas Tekanan (bar) : ");
        bacaBaris(baris, UKURAN_BARIS);
        if (sscanf(baris, "%lf", &batas) != 1) {
            batas = 0;   /* sama seperti nilai */
        }

        valid = validasiSensor(nama, jenis, nilai, batas);
        if (!valid) {
            printf("Data sensor tidak valid!\n");
            printf("Periksa Kembali kode sensor, nama sensor, jenis sensor, nilai sensor dan batas tekanan\n");
            printf("Ulangi pengisian data.\n");
        }
    } while (!valid);

    strcpy(data[jumlah].kode, kode);
    strcpy(data[jumlah].nama, nama);
    data[jumlah].jenis = jenis;
    data[jumlah].nilai = nilai;
    data[jumlah].batas = batas;

    hitungSensor(data, jumlah);   /* titik sambung ke Bagian B */

    return jumlah + 1;
}

/* Tampilkan judul, tabel jenis sensor, dan menu. Tanpa parameter. */
void tampilMenu(void)
{ 
    printf("\nSISTEM MONITORING SENSOR TEKANAN INDUSTRI\n");
    printf("Jenis Sensor\n");
    printf("Kode\tJenis Sensor\tKarakteristik\n");
    printf("1\tSensor Bar\tMenghasilkan pembacaan tekanan dalam satuan bar\n");
    printf("2\tSensor kPa\tMenghasilkan pembacaan tekanan dalam satuan kilopascal (kPa)\n");
    printf("3\tSensor PSI\tMenghasilkan pembacaan tekanan dalam satuan pound per square inch (psi)\n");

    printf("\nMenu\n");
    printf("1. Input Data\n");
    printf("2. Cetak Data\n");
    printf("3. Keluar Program\n");
}

/* Baca pilihan menu, ulangi sampai 1..3.
   Return: pilihan yang valid. Pengecekan hasil sscanf sama seperti
   bacaJumlahSensor. */
int bacaPilihanMenu(void)
{
    char baris[UKURAN_BARIS];
    int pilihan = 0;
    int hasil;   /* hasil sscanf: 1 jika angka berhasil dibaca */
    int valid;

    do {
        printf("\nPilihan: ");
        bacaBaris(baris, UKURAN_BARIS);
        hasil = sscanf(baris, "%d", &pilihan);

        valid = (hasil == 1 && pilihan >= 1 && pilihan <= 3);
        if (!valid) {
            printf("nilai opsi menu tidak valid, masukan nilai 1, 2 atau 3.\n");
        }
    } while (!valid);

    return pilihan;
}
