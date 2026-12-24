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
            printf("Jumlah sensor tidak valid! Masukkan jumlah sensor antara 1  sampai %d\n", MAX_SENSOR);
        }
    }
    while (n < 1 || n > MAX_SENSOR);

    return n; 
}

/* Isi kode dengan "P" + nomor urut 2 digit, mis. 4 -> "P04".
   urutan: input. kode: output (minimal 4 karakter dengan '\0'). */
void buatKode(int urutan, char kode[])
{
    /* TODO: sprintf(kode, "P%02d", urutan); */
}

/* Cek data sensor, semua parameter input.
   Return: 1 jika nama tidak kosong, jenis '1'/'2'/'3', nilai > 0, batas > 0;
   selain itu 0. */
int validasiSensor(char nama[], char jenis, double nilai, double batas)
{
    return 0;   /* TODO: cek keempat syarat di atas */
}

/* Baca satu sensor baru, simpan ke data[jumlah], lalu hitung lewat hitungSensor.
   data: input-output (diisi). jumlah: input, sensor yang sudah ada.
   Return: jumlah + 1. Pemanggil menjamin jumlah < MAX_SENSOR. */
int tambahSensor(Sensor data[], int jumlah)
{
    return jumlah;   /* TODO: buat kode, input sampai valid, simpan, hitungSensor */
}

/* Tampilkan judul, tabel jenis sensor, dan menu. */
void tampilMenu(void)
{
    /* TODO: cetak sesuai tampilan di soal */
}

/* Baca pilihan menu, ulangi sampai 1..3.
   Return: pilihan yang valid. */
int bacaPilihanMenu(void)
{
    return 0;   /* TODO: loop baca pilihan, pesan error jika di luar 1..3 */
}
