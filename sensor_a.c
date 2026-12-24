#include <stdio.h>
#include <string.h>
#include "sensor.h"

/* Baca jumlah maksimal sensor, ulangi sampai 1..MAX_SENSOR.
   Return: jumlah sensor yang valid. */
int bacaJumlahSensor(void)
{
    int n;
    
    do {
        printf("Jumlah sensor (1-%d): ", MAX_SENSOR);
        scanf("%d", &n);

        if (n < 1 || n > MAX_SENSOR) {
            printf("Jumlah sensor tidak valid! Masukkan jumlah sensor antara 1 sampai %d\n", MAX_SENSOR);
        }
    }
    while (n < 1 || n > MAX_SENSOR);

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
    char jenis;
    double nilai;
    double batas;
    int valid;

    buatKode(jumlah + 1, kode);

    printf("Masukan data penggunaan alat berikut:\n");
    do {
        printf("Kode Sensor : %s\n", kode);

        printf("Nama Sensor : ");
        scanf(" %50[^\n]", nama);   /* spasi di depan membuang Enter sisa; maks 50 karakter */
        
        printf("Jenis Sensor (1, 2 atau 3) : ");
        scanf(" %c", &jenis);   /* spasi di depan %c wajib, jika tidak Enter terbaca sebagai jenis */

        printf("Nilai Sensor : ");
        scanf("%lf", &nilai);
        
        printf("Batas Tekanan (bar) : ");
        scanf("%lf", &batas);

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
   Return: pilihan yang valid. */
int bacaPilihanMenu(void)
{
    int pilihan;
    
    do {
        printf("\nPilihan: ");
        scanf("%d", &pilihan);

        if (pilihan < 1 || pilihan > 3) {
            printf("nilai opsi menu tidak valid, masukan nilai 1, 2 atau 3.\n");
        }
    } while (pilihan < 1 || pilihan > 3);

    return pilihan;  
}
