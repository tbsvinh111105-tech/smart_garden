#pragma once

#include "Config.h"

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <ACS712.h>
#include <DHT.h>

// =========================
// WiFi / Blynk
// =========================
extern char ssid[];
extern char pass[];
extern BlynkTimer timer;

// =========================
// Đối tượng phần cứng
// =========================
extern Adafruit_PWMServoDriver pca;
extern DHT dht;
extern ACS712 cambientrai;
extern ACS712 cambienphai;
extern ACS712 cambienquat;

// =========================
// Biến trạng thái toàn cục (VƯỜN)
// =========================
extern int val;

extern float nhiet_do;
extern float do_am;
extern float gia_tri_mua;
extern String trang_thai_troi;
extern bool dat_am;

extern float dong_trai;
extern float dong_phai;
extern float dong_quat;

extern int goc_hien_tai;
extern int trang_thai_mai;
extern int che_do_mai;
extern int canh_bao_mai;

extern int che_do_quat;
extern int dieu_khien_quat;
extern bool loi_quat;

extern int che_do_may_bom_nuoc;
extern int trang_thai_may_bom_nuoc;
extern int trang_thai_may_bom_phan;

extern int che_do_den;
extern int trang_thai_den;

// =========================
// Biến trạng thái toàn cục (RÈM CỬA)
// =========================
extern bool che_do_rem;
extern bool trang_thai_rem;
extern bool rem_dang_dong;

extern unsigned long motorStartTime;
extern bool motorRunning;

extern int gia_tri_anh_sang;
extern unsigned long lastAS;

// =========================
// Bộ đếm thời gian
// =========================
extern unsigned long lastDongCheck;
extern unsigned long lastPrint;
extern unsigned long lastMua;
extern unsigned long lastDHT;
extern unsigned long lastDat;

// =========================
// Trung bình trượt (dòng điện)
// =========================
extern float avg_trai_buf[AVG_WINDOW];
extern float avg_phai_buf[AVG_WINDOW];
extern float avg_quat_buf[AVG_WINDOW];
extern int avg_idx;
extern bool avg_initialized;

// =========================
// Cấu hình bước Servo
// =========================
extern unsigned long lastServoStep;
