#ifndef SENSOR_H
#define SENSOR_H

/* Kontrak bersama Bagian A dan B: ubah hanya setelah disepakati berdua. */
#define MAX_SENSOR  20
#define PSI_KE_BAR  0.0689476   /* 1 psi = 0.0689476 bar */

typedef struct {
    char   kode[10];     /* dibuat otomatis: "P01", "P02", ... */
    char   nama[51];
    char   jenis;        /* karakter '1' Bar, '2' kPa, '3' PSI (bukan angka) */
    double nilai;        /* dalam satuan sesuai jenis */
    double batas;        /* dalam bar */
    double aktual;       /* nilai dalam bar, diisi Bagian B */
    double persen;       /* aktual terhadap batas, diisi Bagian B */
    double kelebihan;    /* diisi Bagian B */
    char   status[15];   /* NORMAL/WARNING/OVERPRESSURE, diisi Bagian B */
} Sensor;

/* Bagian A (Denita) */
int  bacaJumlahSensor(void);
void buatKode(int urutan, char kode[]);
int  validasiSensor(char nama[], char jenis, double nilai, double batas);
int  tambahSensor(Sensor data[], int jumlah);
void tampilMenu(void);
int  bacaPilihanMenu(void);

/* Bagian B (Gisan) */
double konversiKeBar(double nilai, char jenis);
double hitungPersentase(double aktual, double batas);
void   tentukanStatus(double persentase, char status[]);
double hitungKelebihan(double aktual, double batas);
void   hitungSensor(Sensor data[], int indeks);
double hitungRataRata(Sensor data[], int jumlah);
double hitungTotalKelebihan(Sensor data[], int jumlah);
int    hitungJumlahStatus(Sensor data[], int jumlah, char status[]);
int    cariIndeksTertinggi(Sensor data[], int jumlah);
void   namaJenisSensor(char jenis, char hasil[]);
void   cetakLaporan(Sensor data[], int jumlah);

#endif
