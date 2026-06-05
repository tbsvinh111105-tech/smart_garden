#include "Globals.h"

// =========================
// WiFi / Blynk
// =========================
char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASS;
BlynkTimer timer;

// =========================
// Đối tượng phần cứng
// =========================
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40);
DHT dht(DHTPIN, DHTTYPE);
ACS712 cambientrai(ACS712_05B, CHAN_CAMBIEN1);
ACS712 cambienphai(ACS712_05B, CHAN_CAMBIEN2);
ACS712 cambienquat(ACS712_05B, CHAN_CAMBIEN3);

// =========================
// Biến trạng thái toàn cục (VƯỜN)
// =========================
int val = 0;

float nhiet_do = 0.0f;
float do_am = 0.0f;
float gia_tri_mua = 0.0f;
String trang_thai_troi = "";
bool dat_am = false;

float dong_trai = 0.0f;
float dong_phai = 0.0f;
float dong_quat = 0.0f;

int goc_hien_tai = 170;
int trang_thai_mai = 0;
int che_do_mai = 0;
int canh_bao_mai = 0;

int che_do_quat = 0;
int dieu_khien_quat = 0;
bool loi_quat = false;

int che_do_may_bom_nuoc = 0;
int trang_thai_may_bom_nuoc = 0;
int trang_thai_may_bom_phan = 0;

int che_do_den = 0;
int trang_thai_den = 0;

// =========================
// Biến trạng thái toàn cục (RÈM CỬA)
// =========================
bool che_do_rem = 0;
bool trang_thai_rem = 0;
bool rem_dang_dong = false;

unsigned long motorStartTime = 0;
bool motorRunning = false;

int gia_tri_anh_sang = 0;
unsigned long lastAS = 0;

// =========================
// Bộ đếm thời gian
// =========================
unsigned long lastDongCheck = 0;
unsigned long lastPrint = 0;
unsigned long lastMua = 0;
unsigned long lastDHT = 0;
unsigned long lastDat = 0;

// =========================
// Trung bình trượt (dòng điện)
// =========================
float avg_trai_buf[AVG_WINDOW];
float avg_phai_buf[AVG_WINDOW];
float avg_quat_buf[AVG_WINDOW];
int avg_idx = 0;
bool avg_initialized = false;

// =========================
// Cấu hình bước Servo
// =========================
unsigned long lastServoStep = 0;
