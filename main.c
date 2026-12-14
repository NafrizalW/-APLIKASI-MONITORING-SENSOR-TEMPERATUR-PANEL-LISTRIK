#include <stdio.h>
#include "sensor_suhu.h"

/* (procedur) Helper internal untuk membuang sisa karakter di buffer input setelah scanf */
static void bersihkanBufferMenu(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Buang karakter tersisa */
    }
}

/* (function) Meminta input jumlah sensor N sampai berada dalam rentang valid (1..20) */
static int mintaJumlahSensorValid(void) {
    int N;
    int statusBaca;

    do {
        printf("Masukkan jumlah sensor (1 - 20): ");
        statusBaca = scanf("%d", &N);
        bersihkanBufferMenu();

        if (statusBaca != 1 || !isValidJumlahN(N)) {
            printf("Jumlah sensor tidak valid! Masukkan jumlah sensor antara 1 sampai 20\n");
            N = 0;
        }
    } while (!isValidJumlahN(N));

    return N;
}

/* (function) Menampilkan menu utama dan memvalidasi pilihan sampai bernilai 1, 2, atau 3 */
static int mintaOpsiMenuValid(void) {
    int pilihan;
    int statusBaca;

    do {
        printf("\nMenu\n");
        printf("1. Input Data\n");
        printf("2. Cetak Data\n");
        printf("3. Keluar Program\n");
        printf("Pilihan: ");
        statusBaca = scanf("%d", &pilihan);
        bersihkanBufferMenu();

        if (statusBaca != 1 || !isValidMenu(pilihan)) {
            printf("nilai opsi menu tidak valid, masukkan nilai 1, 2 atau 3.\n");
            pilihan = 0;
        }
    } while (!isValidMenu(pilihan));

    return pilihan;
}

/* (function) Titik masuk program utama: mengatur alur awal dan pemanggilan modul menu */
int main(void) {
    DaftarSensorTemp daftar;
    int pilihan;

    tampilkanHeaderInfoTemp();
    createDaftarSensorTemp(&daftar, mintaJumlahSensorValid());

    do {
        pilihan = mintaOpsiMenuValid();
        switch (pilihan) {
            case 1:
                inputDataSensorTemp(&daftar);      /* Tambah & evaluasi data sensor */
                break;
            case 2:
                cetakLaporanTemperatur(&daftar); /* Tampilkan tabel & rekapitulasi */
                break;
            case 3:
                printf("Program selesai.\n");
                break;
        }
    } while (pilihan != 3);

    return 0;
}