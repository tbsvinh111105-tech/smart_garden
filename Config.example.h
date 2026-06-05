#pragma once

// ================================================================
// Secrets are intentionally kept outside Git.
// 1) Copy Secrets.example.h -> Secrets.h
// 2) Fill in your WiFi and Blynk credentials in Secrets.h
// 3) Do NOT commit Secrets.h
// ================================================================
#if defined(__has_include)
  #if __has_include("Secrets.h")
    #include "Secrets.h"
  #endif
#endif

#ifndef BLYNK_TEMPLATE_ID
#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#endif

#ifndef BLYNK_TEMPLATE_NAME
#define BLYNK_TEMPLATE_NAME "YOUR_BLYNK_TEMPLATE_NAME"
#endif

#ifndef BLYNK_AUTH_TOKEN
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"
#endif

#ifndef WIFI_SSID
#define WIFI_SSID "YOUR_WIFI_SSID"
#endif

#ifndef WIFI_PASS
#define WIFI_PASS "YOUR_WIFI_PASSWORD"
#endif

// =========================
// PCA9685 (servo)
// =========================
#define PCA_SDA 21
#define PCA_SCL 22
#define PCA_FREQ 50
#define PCA_SERVO_LEFT_CH 1   // Kênh PCA cho servo trái
#define PCA_SERVO_RIGHT_CH 2  // Kênh PCA cho servo phải
#define PCA_PULSE_MIN 125     // Xung tối thiểu (0 độ)
#define PCA_PULSE_MAX 575     // Xung tối đa (180 độ)

// =========================
// Định nghĩa chân pin (VƯỜN)
// =========================
#define CHAN_CAMBIEN1 32
#define CHAN_CAMBIEN2 35
#define CHAN_CAMBIEN3 39

#define CAMBIENMUA 34
#define CAMBIENDAT 33
#define DHTPIN 27
#define DHTTYPE DHT11

#define RELAY_QUAT 16
#define RELAY_MAYBOM_NUOC 26
#define RELAY_MAYBOM_PHAN 5
#define RELAY_DEN 12

// =========================
// Định nghĩa chân pin (RÈM CỬA)
// =========================
#define CAM_BIEN_ANH_SANG 36
#define RELAY_REM 13
#define L298N_IN1 19
#define L298N_IN2 15
#define L298N_ENA 25

#define TRIG_PIN 14
#define ECHO_PIN 23

// =========================
// Ngưỡng & cấu hình (VƯỜN)
// =========================
#define NGUONG_MUALON 1500
#define NGUONG_MUA 2500
#define NGUONG_TANH 2700

#define NGUONG_NHIETDO 40.0f
#define NGUONG_DOAM 80.0f
#define NGUONG_NHIETDO_SUOI 35.0f

// Dòng (ampere)
#define NGUONG_DONG_AMP 100.0f
#define NGUONG_DONG_QUAT 0.75f

// =========================
// Ngưỡng & cấu hình (RÈM CỬA)
// =========================
#define NGUONG_ANH_DONG 400
#define NGUONG_ANH_MO 400

#define THOI_GIAN_CHAY_TOI_DA 10000  // ms - Timeout an toàn (10 giây)
#define THOI_GIAN_BAO_VE_NHIEU 500   // ms - Motor chạy tối thiểu trước khi tin cảm biến
#define AS_INTERVAL 400              // ms cập nhật cảm biến ánh sáng

// =========================
// Bộ đếm thời gian
// =========================
#define DONG_CHECK_INTERVAL 700
#define PRINT_INTERVAL 1500
#define MUA_INTERVAL 1000
#define DHT_INTERVAL 2000
#define DAT_INTERVAL 1000

// =========================
// Trung bình trượt & servo
// =========================
#define AVG_WINDOW 6
#define SERVO_STEP_MS 10
