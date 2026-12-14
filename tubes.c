#include <stdio.h>
#include <string.h>

#define MAX_SENSOR  20
#define PSI_KE_BAR  0.0689476

typedef struct {
    char   kode[10];
    char   nama[51];
    int    jenis;
    double nilai;
    double batas;
    double aktual;
    double persen;
    double kelebihan;
    char   status[15];
} Sensor;


/* ===== PROTOTYPE BAGIAN A ===== */
int  bacaJumlahSensor(void);
int  validasiSensor(char kode[], char nama[], int jenis, double nilai, double batas);
int  kodeSudahAda(Sensor data[], int jumlah, char kode[]);
int  tambahSensor(Sensor data[], int jumlah);
void tampilMenu(void);
int  bacaPilihanMenu(void);

/* ===== PROTOTYPE BAGIAN B ===== */
double konversiKeBar(double nilai, int jenis);
double hitungPersentase(double aktual, double batas);
void   tentukanStatus(double persentase, char status[]);
double hitungKelebihan(double aktual, double batas);
void   hitungSensor(Sensor data[], int indeks);
double hitungRataRata(Sensor data[], int jumlah);
double hitungTotalKelebihan(Sensor data[], int jumlah);
int    hitungJumlahStatus(Sensor data[], int jumlah, char status[]);
int    cariIndeksTertinggi(Sensor data[], int jumlah);
void   namaJenisSensor(int jenis, char hasil[]);
void   cetakLaporan(Sensor data[], int jumlah);


/* ===== BAGIAN A ===== */
int main(void)
{
    Sensor data[MAX_SENSOR];
    int jumlah = 0;
    int maksimum;
    int pilihan;

    (void)data; (void)jumlah; (void)maksimum; (void)pilihan;
    return 0;
}

int bacaJumlahSensor(void)
{
    return 0;
}

int validasiSensor(char kode[], char nama[], int jenis, double nilai, double batas)
{
    return 0;
}

int kodeSudahAda(Sensor data[], int jumlah, char kode[])
{
    return 0;
}

int tambahSensor(Sensor data[], int jumlah)
{
    return jumlah;
}

void tampilMenu(void)
{
}

int bacaPilihanMenu(void)
{
    return 0;
}


/* ===== BAGIAN B ===== */
double konversiKeBar(double nilai, int jenis)
{
    return 0.0;
}

double hitungPersentase(double aktual, double batas)
{
    return 0.0;
}

void tentukanStatus(double persentase, char status[])
{
}

double hitungKelebihan(double aktual, double batas)
{
    return 0.0;
}

void hitungSensor(Sensor data[], int indeks)
{
}

double hitungRataRata(Sensor data[], int jumlah)
{
    return 0.0;
}

double hitungTotalKelebihan(Sensor data[], int jumlah)
{
    return 0.0;
}

int hitungJumlahStatus(Sensor data[], int jumlah, char status[])
{
    return 0;
}

int cariIndeksTertinggi(Sensor data[], int jumlah)
{
    return -1;
}

void namaJenisSensor(int jenis, char hasil[])
{
    hasil[0] = '\0';
}

void cetakLaporan(Sensor data[], int jumlah)
{
}