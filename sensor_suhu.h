#ifndef SENSOR_SUHU_H
#define SENSOR_SUHU_H

#include <stdbool.h>

/* Batas maksimum sensor yang dapat dikelola sesuai spesifikasi */
#define MAX_SENSOR 20

/* Ambang batas persentase temperatur untuk menentukan status operasi */
#define BATAS_PERSEN_WARNING  80.0f
#define BATAS_PERSEN_OVERHEAT 100.0f

/* Konstanta konversi suhu ke satuan Celsius */
#define OFFSET_KELVIN         273.15f
#define OFFSET_FAHRENHEIT     32.0f
#define FAKTOR_FAHRENHEIT_NUM 5.0f
#define FAKTOR_FAHRENHEIT_DEN 9.0f

/* ADT Record: menyimpan data mentah dan hasil evaluasi 1 sensor temperatur panel */
typedef struct {
    char kodeSensor[10];      /* Kode unik otomatis, misal: T01, T02, T03 */
    char namaPanel[50];       /* Nama panel listrik yang dipantau */
    int jenisSensor;          /* 1 = Celsius (°C), 2 = Fahrenheit (°F), 3 = Kelvin (K) */
    float nilaiSensor;        /* Nilai pembacaan awal dari sensor */
    float batasTemperatur;    /* Batas maksimum temperatur yang diizinkan (°C) */
    float temperaturAktual;   /* Hasil konversi temperatur dalam satuan °C */
    float persentaseTemp;     /* Persentase temperatur aktual terhadap batas (%) */
    float kelebihanTemp;      /* Selisih suhu saat status OVERHEAT (°C) */
    char status[15];          /* Status temperatur: NORMAL, WARNING, atau OVERHEAT */
} SensorTemperatur;

/* ADT Array of Record: menyimpan kumpulan sensor aktif dan kapasitas N */
typedef struct {
    SensorTemperatur data[MAX_SENSOR];
    int jumlahAktif;          /* Jumlah sensor yang sudah berhasil diinput */
    int kapasitasMaks;        /* Target jumlah sensor N (rentang 1 s.d. 20) */
} DaftarSensorTemp;

/* === MODUL INISIALISASI & VALIDASI === */
void createDaftarSensorTemp(DaftarSensorTemp *D, int N);
bool isValidJumlahN(int N);
bool isValidMenu(int opsi);
bool isKodeValid(const char kode[]);
bool isNamaPanelValid(const char nama[]);
bool isJenisSensorValid(int jenis);
int mintaJenisSensorValid(void);
bool isNilaiBatasValid(float nilaiSensor, float batasTemperatur);
bool isDataSensorTempValid(const SensorTemperatur *S);

/* === MODUL KOMPUTASI (DIPISAH PER RUMUS AGAR HIGH COHESION) === */
float hitungTemperaturAktual(int jenisSensor, float nilaiSensor);
float hitungPersentaseTemperatur(float tempAktual, float batasTemp);
void tentukanStatusTemperatur(float persentaseTemp, char statusOut[]);
float hitungKelebihanTemperatur(float tempAktual, float batasTemp, const char status[]);
void evaluasiSensorTemperatur(SensorTemperatur *S);
const char* getNamaJenisSensorTemp(int jenis);

/* === MODUL MANAJEMEN DATA & INPUT === */
bool tambahSensorTempKeDaftar(DaftarSensorTemp *D, SensorTemperatur S);
void inputDataSensorTemp(DaftarSensorTemp *D);

/* === MODUL REKAPITULASI === */
float hitungRataRataTemperatur(const DaftarSensorTemp *D);
float hitungTotalKelebihanTemperatur(const DaftarSensorTemp *D);
int hitungJumlahStatusTemp(const DaftarSensorTemp *D, const char targetStatus[]);
int cariIndeksTemperaturTertinggi(const DaftarSensorTemp *D);

/* === MODUL LAPORAN / OUTPUT === */
void tampilkanHeaderInfoTemp(void);
void cetakLaporanTemperatur(const DaftarSensorTemp *D);

#endif