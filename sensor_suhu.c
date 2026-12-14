#include <stdio.h>
#include <string.h>
#include "sensor_suhu.h"

/* Sub-fungsi internal khusus modul cetak agar setiap bagian laporan terpisah rapi */
static void cetakTabelSensorTemp(const DaftarSensorTemp *D); /* (procedur) Mencetak tabel seluruh data sensor temperatur yang tercatat */
static void cetakRingkasanStatistikTemp(const DaftarSensorTemp *D); /* (procedur) Mencetak rata-rata temperatur, total kelebihan, dan rekap status */
static void cetakSensorTemperaturTertinggi(const DaftarSensorTemp *D);  /* (procedur) Mencetak data sensor dengan temperatur aktual (°C) paling tinggi */
/* Syntax static berfungsi untuk membatasi cakupan fungsi hanya dalam file ini */

/* (procedur) Helper internal untuk membersihkan sisa karakter salah input di buffer keyboard (intinya mencegah infinit loop) */
static void bersihkanBufferInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Buang karakter tersisa sampai newline */
    }
}

/* (procedur) Mengatur jumlah data awal 0 dan menyimpan kapasitas maksimum N */
void createDaftarSensorTemp(DaftarSensorTemp *D, int N) {
    if (D == NULL) return;
    D->jumlahAktif = 0;
    D->kapasitasMaks = N;
}

/* (function) Validasi N agar berada pada rentang 1 sampai MAX_SENSOR (20) */
bool isValidJumlahN(int N) {
    return (N >= 1 && N <= MAX_SENSOR);
}

/* (function) Validasi pilihan menu utama */
bool isValidMenu(int opsi) {
    return (opsi >= 1 && opsi <= 3);
}

/* (function) Validasi string kode sensor tidak kosong */
bool isKodeValid(const char kode[]) {
    return (kode != NULL && strlen(kode) > 0);
}

/* (function) Validasi string nama panel tidak kosong */
bool isNamaPanelValid(const char nama[]) {
    return (nama != NULL && strlen(nama) > 0);
}

/* (function) Validasi jenis sensor hanya 1, 2, atau 3 */
bool isJenisSensorValid(int jenis) {
    return (jenis >= 1 && jenis <= 3);
}

/* (function) Meminta jenis sensor sampai user memasukkan angka 1, 2, atau 3 */
int mintaJenisSensorValid(void) {
    int jenis;
    int statusBaca;

    do {
        printf("Jenis Sensor (1/2/3)    : ");
        statusBaca = scanf("%d", &jenis);
        bersihkanBufferInput();

        if (statusBaca != 1 || !isJenisSensorValid(jenis)) {
            printf("Jenis sensor tidak ada di pilihan! Masukkan 1, 2, atau 3.\n");
            jenis = 0;
        }
    } while (!isJenisSensorValid(jenis));

    return jenis;
}

/* (function) Validasi nilai sensor dan batas temperatur harus lebih besar dari 0 */
bool isNilaiBatasValid(float nilaiSensor, float batasTemperatur) {
    return (nilaiSensor > 0.0f && batasTemperatur > 0.0f);
}

/* (function) Mengecek seluruh syarat validitas data sensor temperatur */
bool isDataSensorTempValid(const SensorTemperatur *S) {
    if (S == NULL) return false;
    return isKodeValid(S->kodeSensor) &&
           isNamaPanelValid(S->namaPanel) &&
           isJenisSensorValid(S->jenisSensor) &&
           isNilaiBatasValid(S->nilaiSensor, S->batasTemperatur);
}

/* (function) Konversi suhu ke Celsius: 1 = Celsius, 2 = Fahrenheit, 3 = Kelvin */
float hitungTemperaturAktual(int jenisSensor, float nilaiSensor) {
    switch (jenisSensor) {
        case 1:
            return nilaiSensor;
        case 2:
            /* Menggunakan 5.0f / 9.0f agar tidak terjadi pembagian integer 0 */
            return (nilaiSensor - OFFSET_FAHRENHEIT) * (FAKTOR_FAHRENHEIT_NUM / FAKTOR_FAHRENHEIT_DEN);
        case 3:
            return nilaiSensor - OFFSET_KELVIN;
        default:
            return 0.0f;
    }
}

/* (function) Rumus persentase temperatur terhadap batas maksimum (cegah pembagian nol) */
float hitungPersentaseTemperatur(float tempAktual, float batasTemp) {
    if (batasTemp <= 0.0f) return 0.0f;
    return (tempAktual / batasTemp) * 100.0f;
}

/* (procedur) Menentukan status berdasarkan persentase temperatur */
void tentukanStatusTemperatur(float persentaseTemp, char statusOut[]) {
    if (persentaseTemp < BATAS_PERSEN_WARNING) {
        strcpy(statusOut, "NORMAL");
    } else if (persentaseTemp <= BATAS_PERSEN_OVERHEAT) {
        strcpy(statusOut, "WARNING");
    } else {
        strcpy(statusOut, "OVERHEAT");
    }
}

/* (function) Menghitung kelebihan temperatur hanya jika statusnya OVERHEAT */
float hitungKelebihanTemperatur(float tempAktual, float batasTemp, const char status[]) {
    if (status != NULL && strcmp(status, "OVERHEAT") == 0) {
        float selisih = tempAktual - batasTemp;
        return (selisih > 0.0f) ? selisih : 0.0f;
    }
    return 0.0f;
}

/* (procedur) Mengisi seluruh field hasil hitungan pada struct SensorTemperatur secara berurutan */
void evaluasiSensorTemperatur(SensorTemperatur *S) {
    if (S == NULL) return;
    S->temperaturAktual = hitungTemperaturAktual(S->jenisSensor, S->nilaiSensor);
    S->persentaseTemp = hitungPersentaseTemperatur(S->temperaturAktual, S->batasTemperatur);
    tentukanStatusTemperatur(S->persentaseTemp, S->status);
    S->kelebihanTemp = hitungKelebihanTemperatur(S->temperaturAktual, S->batasTemperatur, S->status);
}

/* (function) Konversi angka jenis sensor ke nama jenis untuk tampilan laporan */
const char* getNamaJenisSensorTemp(int jenis) {
    switch (jenis) {
        case 1: return "Celsius";
        case 2: return "Fahrenheit";
        case 3: return "Kelvin";
        default: return "Tidak Diketahui";
    }
}

/* (function) Menyimpan data sensor yang sudah dievaluasi ke slot array berikutnya */
bool tambahSensorTempKeDaftar(DaftarSensorTemp *D, SensorTemperatur S) {
    if (D == NULL || D->jumlahAktif >= D->kapasitasMaks) {
        return false;
    }
    evaluasiSensorTemperatur(&S);
    D->data[D->jumlahAktif] = S;
    D->jumlahAktif++;
    return true;
}

/* (procedur) Meminta input data sensor dari keyboard dan mengulang jika ada data tidak valid */
void inputDataSensorTemp(DaftarSensorTemp *D) {
    if (D == NULL) return;

    /* Cegah input melebihi batas jumlah sensor N */
    if (D->jumlahAktif >= D->kapasitasMaks) {
        printf("\nKapasitas penyimpanan sensor (%d) sudah penuh!\n", D->kapasitasMaks);
        return;
    }

    SensorTemperatur temp;
    bool inputSukses;

    /* Membuat kode unik otomatis berformat T01, T02, dst. */
    sprintf(temp.kodeSensor, "T%02d", D->jumlahAktif + 1);

    do {
        inputSukses = true;
        temp.namaPanel[0] = '\0';
        temp.jenisSensor = 0;
        temp.nilaiSensor = 0.0f;
        temp.batasTemperatur = 0.0f;

        printf("\nMasukkan data sensor:\n");
        printf("Kode Sensor             : %s\n", temp.kodeSensor);

        printf("Nama Panel              : ");
        scanf(" %[^\n]", temp.namaPanel);
        bersihkanBufferInput();

        /* Langsung minta ulang di baris Jenis Sensor jika di luar 1, 2, atau 3 */
        temp.jenisSensor = mintaJenisSensorValid();

        printf("Nilai Sensor            : ");
        if (scanf("%f", &temp.nilaiSensor) != 1) {
            inputSukses = false;
        }
        bersihkanBufferInput();

        if (inputSukses) {
            printf("Batas Temperatur        : ");
            if (scanf("%f", &temp.batasTemperatur) != 1) {
                inputSukses = false;
            }
            bersihkanBufferInput();
        }

        if (!inputSukses || !isDataSensorTempValid(&temp)) {
            printf("\nData Sensor tidak Valid!\n");
            printf("Ulangi pengisian data.\n");
            inputSukses = false;
        }
    } while (!inputSukses);

    if (tambahSensorTempKeDaftar(D, temp)) {
        printf("Data sensor %s berhasil ditambahkan!\n", temp.kodeSensor);
    }
}

/* (function) Menghitung rata-rata temperatur aktual (°C) seluruh panel aktif */
float hitungRataRataTemperatur(const DaftarSensorTemp *D) {
    if (D == NULL || D->jumlahAktif == 0) return 0.0f;

    float totalTemp = 0.0f;
    for (int i = 0; i < D->jumlahAktif; i++) {
        totalTemp += D->data[i].temperaturAktual;
    }
    return totalTemp / (float)D->jumlahAktif;
}

/* (function) Menjumlahkan kelebihan temperatur dari semua panel berstatus OVERHEAT */
float hitungTotalKelebihanTemperatur(const DaftarSensorTemp *D) {
    if (D == NULL) return 0.0f;

    float totalKelebihan = 0.0f;
    for (int i = 0; i < D->jumlahAktif; i++) {
        if (strcmp(D->data[i].status, "OVERHEAT") == 0) {
            totalKelebihan += D->data[i].kelebihanTemp;
        }
    }
    return totalKelebihan;
}

/* (function) Menghitung jumlah sensor yang statusnya cocok dengan targetStatus */
int hitungJumlahStatusTemp(const DaftarSensorTemp *D, const char targetStatus[]) {
    if (D == NULL || targetStatus == NULL) return 0;

    int count = 0;
    for (int i = 0; i < D->jumlahAktif; i++) {
        if (strcmp(D->data[i].status, targetStatus) == 0) {
            count++;
        }
    }
    return count;
}

/* (function) Menentukan indeks sensor dengan temperatur aktual (°C) paling tinggi */
int cariIndeksTemperaturTertinggi(const DaftarSensorTemp *D) {
    if (D == NULL || D->jumlahAktif == 0) return -1;

    int idxMax = 0;
    for (int i = 1; i < D->jumlahAktif; i++) {
        if (D->data[i].temperaturAktual > D->data[idxMax].temperaturAktual) {
            idxMax = i;
        }
    }
    return idxMax;
}

/* (procedur) Mencetak judul aplikasi dan tabel jenis sensor di awal program */
void tampilkanHeaderInfoTemp(void) {
    printf("==========================================================================\n");
    printf("           SISTEM MONITORING SENSOR TEMPERATUR PANEL LISTRIK             \n");
    printf("==========================================================================\n");
    printf("Kode | Jenis Sensor      | Karakteristik\n");
    printf("-----+-------------------+----------------------------------------------\n");
    printf("  1  | Sensor Celsius    | Menghasilkan pembacaan temperatur dalam °C\n");
    printf("  2  | Sensor Fahrenheit | Menghasilkan pembacaan temperatur dalam °F\n");
    printf("  3  | Sensor Kelvin     | Menghasilkan pembacaan temperatur dalam K\n");
    printf("==========================================================================\n\n");
}

/* (procedur) Mencetak tabel seluruh data sensor temperatur yang tercatat */
static void cetakTabelSensorTemp(const DaftarSensorTemp *D) {
    printf("\n===========================================================================================\n");
    printf("                       MONITORING SENSOR TEMPERATUR PANEL LISTRIK                          \n");
    printf("===========================================================================================\n");
    printf("%-6s %-22s %-13s %-13s %-11s %-10s %-10s\n",
           "Kode", "Nama Panel", "Jenis Sensor", "Nilai Sensor", "Batas(C)", "Temp(C)", "Status");
    printf("-------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < D->jumlahAktif; i++) {
        const SensorTemperatur *s = &D->data[i];
        printf("%-6s %-22s %-13s %-13.2f %-11.2f %-10.2f %-10s\n",
               s->kodeSensor,
               s->namaPanel,
               getNamaJenisSensorTemp(s->jenisSensor),
               s->nilaiSensor,
               s->batasTemperatur,
               s->temperaturAktual,
               s->status);
    }
    printf("===========================================================================================\n");
}

/* (procedur) mencetak rata-rata temperatur, total kelebihan, dan rekap status */
static void cetakRingkasanStatistikTemp(const DaftarSensorTemp *D) {
    printf("Rata-rata Temperatur : %.2f C\n", hitungRataRataTemperatur(D));
    printf("Total Kelebihan      : %.2f C\n", hitungTotalKelebihanTemperatur(D));

    printf("\nJumlah Sensor:\n");
    printf("NORMAL   : %d\n", hitungJumlahStatusTemp(D, "NORMAL"));
    printf("WARNING  : %d\n", hitungJumlahStatusTemp(D, "WARNING"));
    printf("OVERHEAT : %d\n", hitungJumlahStatusTemp(D, "OVERHEAT"));
}

/* (procedur) mencetak detail panel/sensor dengan temperatur tertinggi */
static void cetakSensorTemperaturTertinggi(const DaftarSensorTemp *D) {
    int idxMax = cariIndeksTemperaturTertinggi(D);
    if (idxMax != -1) {
        const SensorTemperatur *maks = &D->data[idxMax];
        printf("\nSensor dengan Temperatur Tertinggi:\n");
        printf("Kode Sensor        : %s\n", maks->kodeSensor);
        printf("Nama Panel         : %s\n", maks->namaPanel);
        printf("Jenis Sensor       : %s\n", getNamaJenisSensorTemp(maks->jenisSensor));
        printf("Temperatur Aktual  : %.2f C\n", maks->temperaturAktual);
        printf("Batas Temperatur   : %.2f C\n", maks->batasTemperatur);
        printf("Kelebihan Temp     : %.2f C\n", maks->kelebihanTemp);
    }
    printf("===========================================================================================\n");
}

/* (procedur) Menggabungkan seluruh bagian laporan dalam satu modul cetak terpisah */
void cetakLaporanTemperatur(const DaftarSensorTemp *D) {
    if (D == NULL || D->jumlahAktif == 0) {
        printf("\nBelum ada data sensor yang dicatat. Silakan pilih menu 1 terlebih dahulu.\n");
        return;
    }

    cetakTabelSensorTemp(D);
    cetakRingkasanStatistikTemp(D);
    cetakSensorTemperaturTertinggi(D);
}