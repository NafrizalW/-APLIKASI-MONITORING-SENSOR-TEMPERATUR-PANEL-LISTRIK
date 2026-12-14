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
void createDaftarSensorTemp(DaftarSensorTemp *D, int N); /* (procedur) Inisialisasi daftar sensor dengan kapasitas N */
bool isValidJumlahN(int N); /* (function) Mengecek apakah jumlah sensor N berada dalam rentang valid (1..20) */
bool isValidMenu(int opsi); /* (function) Mengecek apakah opsi menu bernilai 1, 2, atau 3 */
bool isKodeValid(const char kode[]); /* (function) Mengecek apakah kode sensor valid (T01, T02, dst.) */
bool isNamaPanelValid(const char nama[]); /* (function) Mengecek apakah nama panel valid (tidak kosong dan tidak melebihi 50 karakter) */
bool isJenisSensorValid(int jenis); /* (function) Mengecek apakah jenis sensor valid */
int mintaJenisSensorValid(void); /* (function) Meminta input jenis sensor yang valid */
bool isNilaiBatasValid(float nilaiSensor, float batasTemperatur); /* (function) Mengecek apakah nilai batas temperatur valid */
bool isDataSensorTempValid(const SensorTemperatur *S); /* (function) Mengecek apakah data sensor temperatur valid */

/* === MODUL KOMPUTASI (DIPISAH PER RUMUS AGAR HIGH COHESION) === */
float hitungTemperaturAktual(int jenisSensor, float nilaiSensor); /* (function) Menghitung temperatur aktual berdasarkan jenis dan nilai sensor */
float hitungPersentaseTemperatur(float tempAktual, float batasTemp); /* (function) Menghitung persentase temperatur terhadap batas */
void tentukanStatusTemperatur(float persentaseTemp, char statusOut[]); /* (function) Menentukan status temperatur berdasarkan persentase */
float hitungKelebihanTemperatur(float tempAktual, float batasTemp, const char status[]); /* (function) Menghitung kelebihan temperatur berdasarkan status */
void evaluasiSensorTemperatur(SensorTemperatur *S); /* (procedur) Menilai kondisi sensor temperatur */
const char* getNamaJenisSensorTemp(int jenis); /* (function) Mendapatkan nama jenis sensor berdasarkan kode jenis */

/* === MODUL MANAJEMEN DATA & INPUT === */
bool tambahSensorTempKeDaftar(DaftarSensorTemp *D, SensorTemperatur S); /* (function) Menambahkan data sensor ke daftar jika valid dan kapasitas belum penuh */
void inputDataSensorTemp(DaftarSensorTemp *D); /* (procedur) Meminta input data sensor dari keyboard dan mengulang jika ada data tidak valid */

/* === MODUL REKAPITULASI === */
float hitungRataRataTemperatur(const DaftarSensorTemp *D); /* (function) Menghitung rata-rata temperatur aktual (°C) seluruh panel aktif */
float hitungTotalKelebihanTemperatur(const DaftarSensorTemp *D); /* (function) Menjumlahkan kelebihan temperatur dari semua panel berstatus OVERHEAT */
int hitungJumlahStatusTemp(const DaftarSensorTemp *D, const char targetStatus[]); /* (function) Menghitung jumlah sensor yang statusnya cocok dengan targetStatus */
int cariIndeksTemperaturTertinggi(const DaftarSensorTemp *D); /* (function) Menentukan indeks sensor dengan temperatur aktual (°C) paling tinggi */

/* === MODUL LAPORAN / OUTPUT === */
void tampilkanHeaderInfoTemp(void); /* (procedur) Mencetak judul aplikasi dan tabel jenis sensor di awal program */
void cetakLaporanTemperatur(const DaftarSensorTemp *D); /* (procedur) Menggabungkan seluruh bagian laporan dalam satu modul cetak terpisah */

#endif