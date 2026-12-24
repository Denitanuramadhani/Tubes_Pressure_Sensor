#include <stdio.h>
#include "sensor.h"

int main(void)
{
    Sensor data[MAX_SENSOR];
    int jumlah = 0;     /* sensor yang sudah tersimpan */
    int maksimum;       /* batas sensor yang diminta pengguna */
    int pilihan;

    maksimum = bacaJumlahSensor();

    do {
        tampilMenu();
        pilihan = bacaPilihanMenu();

        /* bacaPilihanMenu menjamin pilihan 1..3, jadi tanpa default */
        switch (pilihan) {
            case 1:
                if (jumlah < maksimum) {
                    jumlah = tambahSensor(data, jumlah);
                } else {
                    printf("Data sudah penuh, tidak bisa menambah sensor lagi.\n");
                }
                break;
            case 2:
                /* laporan butuh minimal satu sensor (hindari bagi dengan nol) */
                if (jumlah == 0) {
                    printf("Belum ada data sensor.\n");
                } else {
                    cetakLaporan(data, jumlah);
                }
                break;
            case 3:
                printf("Program selesai.\n");
                break;
        }
    } while (pilihan != 3);

    return 0;
}
