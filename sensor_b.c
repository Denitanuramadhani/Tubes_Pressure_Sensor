#include <stdio.h>
#include <string.h>
#include "sensor.h"

#define LEBAR_LAPORAN  115   /* lebar garis pemisah laporan */

/* Cetak garis dari karakter yang sama sepanjang panjang, lalu pindah baris.
   Hanya dipakai di file ini. */
static void cetakGaris(char karakter, int panjang)
{
    int i;

    for (i = 0; i < panjang; i++) {
        putchar(karakter);
    }
    putchar('\n');
}

/* Ubah nilai sensor ke satuan bar.
   Bar: tetap. kPa: dibagi 100. PSI: dikali PSI_KE_BAR.
   nilai: input. jenis: input, '1' / '2' / '3'.
   Return: tekanan dalam bar. */
double konversiKeBar(double nilai, char jenis)
{
    if (jenis == '2') {
        return nilai / 100.0;
    }
    if (jenis == '3') {
        return nilai * PSI_KE_BAR;
    }
    return nilai;   /* jenis '1': sudah dalam bar */
}

/* Persentase tekanan aktual terhadap batas maksimum.
   aktual, batas: input (bar). Return: aktual / batas * 100. */
double hitungPersentase(double aktual, double batas)
{
    return aktual / batas * 100.0;
}

/* Tentukan status dari persentase.
   persentase: input. status: output, "NORMAL" (< 80),
   "WARNING" (80 sampai 100, tepat 100 masih WARNING),
   atau "OVERPRESSURE" (> 100). */
void tentukanStatus(double persentase, char status[])
{
    if (persentase < 80.0) {
        strcpy(status, "NORMAL");
    } else if (persentase <= 100.0) {
        strcpy(status, "WARNING");
    } else {
        strcpy(status, "OVERPRESSURE");
    }
}

/* Kelebihan tekanan di atas batas.
   aktual, batas: input (bar).
   Return: aktual - batas jika aktual > batas, selain itu 0. */
double hitungKelebihan(double aktual, double batas)
{
    if (aktual > batas) {
        return aktual - batas;
    }
    return 0.0;
}

/* Hitung semua field turunan untuk data[indeks].
   data: input-output. indeks: input.
   Diisi: aktual, persen, status, kelebihan. */
void hitungSensor(Sensor data[], int indeks)
{
    data[indeks].aktual = konversiKeBar(data[indeks].nilai, data[indeks].jenis);
    data[indeks].persen = hitungPersentase(data[indeks].aktual, data[indeks].batas);
    tentukanStatus(data[indeks].persen, data[indeks].status);
    data[indeks].kelebihan = hitungKelebihan(data[indeks].aktual, data[indeks].batas);
}

/* Rata-rata tekanan aktual seluruh sensor.
   data, jumlah: input. Return: rata-rata (bar), 0 jika jumlah == 0. */
double hitungRataRata(Sensor data[], int jumlah)
{
    double total = 0.0;
    int i;

    if (jumlah == 0) {
        return 0.0;
    }
    for (i = 0; i < jumlah; i++) {
        total = total + data[i].aktual;
    }
    return total / jumlah;
}

/* Total kelebihan tekanan, hanya dari sensor berstatus OVERPRESSURE.
   data, jumlah: input. Return: total kelebihan (bar). */
double hitungTotalKelebihan(Sensor data[], int jumlah)
{
    double total = 0.0;
    int i;

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].status, "OVERPRESSURE") == 0) {
            total = total + data[i].kelebihan;
        }
    }
    return total;
}

/* Hitung banyak sensor dengan status tertentu.
   data, jumlah, status: input. Return: banyak sensor yang statusnya sama. */
int hitungJumlahStatus(Sensor data[], int jumlah, char status[])
{
    int hitung = 0;
    int i;

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].status, status) == 0) {
            hitung++;
        }
    }
    return hitung;
}

/* Cari sensor dengan tekanan aktual (bar) tertinggi, bukan nilai mentah.
   data, jumlah: input.
   Return: indeks sensor tertinggi, -1 jika jumlah == 0. */
int cariIndeksTertinggi(Sensor data[], int jumlah)
{
    int tertinggi = 0;
    int i;

    if (jumlah == 0) {
        return -1;
    }
    for (i = 1; i < jumlah; i++) {
        if (data[i].aktual > data[tertinggi].aktual) {
            tertinggi = i;
        }
    }
    return tertinggi;
}

/* Ubah kode jenis menjadi teks.
   jenis: input. hasil: output, minimal 11 karakter dengan '\0'. */
void namaJenisSensor(char jenis, char hasil[])
{
    if (jenis == '1') {
        strcpy(hasil, "Sensor Bar");
    } else if (jenis == '2') {
        strcpy(hasil, "Sensor kPa");
    } else if (jenis == '3') {
        strcpy(hasil, "Sensor PSI");
    } else {
        strcpy(hasil, "-");
    }
}

/* Tampilkan tabel seluruh sensor dan rekapitulasinya.
   data, jumlah: input. Jika jumlah == 0 hanya menampilkan pesan. */
void cetakLaporan(Sensor data[], int jumlah)
{
    int i;
    int tertinggi;
    char teksJenis[15];

    if (jumlah == 0) {
        printf("Belum ada data sensor.\n");
        return;
    }

    cetakGaris('=', LEBAR_LAPORAN);
    printf("%40s%s\n", "", "MONITORING SENSOR TEKANAN INDUSTRI");
    cetakGaris('=', LEBAR_LAPORAN);
    printf("%-5s %-28s %-12s %12s %19s %20s  %-12s\n",
           "Kode", "Nama Peralatan", "Jenis Sensor", "Nilai Sensor",
           "Batas Tekanan (bar)", "Tekanan Aktual (bar)", "Status");
    cetakGaris('-', LEBAR_LAPORAN);

    for (i = 0; i < jumlah; i++) {
        namaJenisSensor(data[i].jenis, teksJenis);
        printf("%-5s %-28s %-12s %12.3f %19.2f %20.2f  %-12s\n",
               data[i].kode, data[i].nama, teksJenis, data[i].nilai,
               data[i].batas, data[i].aktual, data[i].status);
    }
    cetakGaris('-', LEBAR_LAPORAN);

    printf("Rata-rata Tekanan : %.2f bar\n", hitungRataRata(data, jumlah));
    printf("Total Kelebihan   : %.2f bar\n", hitungTotalKelebihan(data, jumlah));

    printf("\nJumlah Sensor:\n");
    printf("NORMAL       : %d\n", hitungJumlahStatus(data, jumlah, "NORMAL"));
    printf("WARNING      : %d\n", hitungJumlahStatus(data, jumlah, "WARNING"));
    printf("OVERPRESSURE : %d\n", hitungJumlahStatus(data, jumlah, "OVERPRESSURE"));

    tertinggi = cariIndeksTertinggi(data, jumlah);
    namaJenisSensor(data[tertinggi].jenis, teksJenis);
    printf("\nSensor dengan Tekanan Tertinggi:\n");
    printf("Kode Sensor       : %s\n", data[tertinggi].kode);
    printf("Nama Peralatan    : %s\n", data[tertinggi].nama);
    printf("Jenis Sensor      : %s\n", teksJenis);
    printf("Nilai Sensor      : %.3f\n", data[tertinggi].nilai);
    printf("Tekanan Aktual    : %.2f bar\n", data[tertinggi].aktual);
    printf("Batas Tekanan     : %.2f bar\n", data[tertinggi].batas);
    printf("Kelebihan Tekanan : %.2f bar\n", data[tertinggi].kelebihan);
    cetakGaris('=', LEBAR_LAPORAN);
}
