#include "Config.h"
#include "Globals.h"
#include "Utils.h"
#include "Sensors.h"
#include "CurrentProtection.h"
#include "DeviceControl.h"
#include "BlynkHandlers.h"
#include "Debug.h"

// ======================================================================
// SETUP
// ======================================================================

void setup()
{
    Serial.begin(115200);

    // Pin cấu hình VƯỜN
    pinMode(RELAY_QUAT, OUTPUT);
    pinMode(RELAY_MAYBOM_NUOC, OUTPUT);
    pinMode(RELAY_MAYBOM_PHAN, OUTPUT);
    pinMode(RELAY_DEN, OUTPUT);
    pinMode(CAMBIENDAT, INPUT);

    digitalWrite(RELAY_QUAT, LOW);
    digitalWrite(RELAY_MAYBOM_NUOC, LOW);
    digitalWrite(RELAY_MAYBOM_PHAN, LOW);
    digitalWrite(RELAY_DEN, LOW);

    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    // RÈM pins
    pinMode(RELAY_REM, OUTPUT);
    pinMode(L298N_IN1, OUTPUT);
    pinMode(L298N_IN2, OUTPUT);
    pinMode(L298N_ENA, OUTPUT);
    pinMode(CAM_BIEN_ANH_SANG, INPUT);

    digitalWrite(RELAY_REM, LOW);
    digitalWrite(L298N_IN1, LOW);
    digitalWrite(L298N_IN2, LOW);
    digitalWrite(L298N_ENA, LOW);

    // Khởi tạo Blynk
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

    // PCA init
    Wire.begin(PCA_SDA, PCA_SCL);
    pca.begin();
    pca.setPWMFreq(PCA_FREQ);

    pcaServoWrite(PCA_SERVO_LEFT_CH, goc_hien_tai);
    pcaServoWrite(PCA_SERVO_RIGHT_CH, 180 - goc_hien_tai);

    // DHT begin
    dht.begin();

    // Calibration ACS712
    cambientrai.calibrate();
    cambienphai.calibrate();
    cambienquat.calibrate();

    // avg init
    avg_init();

    // Timers
    timer.setInterval(MUA_INTERVAL, cap_nhat_cam_bien_mua);
    timer.setInterval(DHT_INTERVAL, cap_nhat_nhiet_do_do_am);
    timer.setInterval(DAT_INTERVAL, cap_nhat_do_am_dat);
    timer.setInterval(AS_INTERVAL, cap_nhat_cam_bien_anh_sang);

    timer.setInterval(2000L, gui_du_lieu_len_blynk);
    timer.setInterval(300L, gui_dong_len_blynk);
    timer.setInterval(200L, xu_ly_rem);

    Serial.println("He thong san sang.");
}

// ======================================================================
// LOOP
// ======================================================================

void loop()
{
    Blynk.run();
    timer.run();

    // 1) Update moving average and check currents
    kiem_tra_dong_servo();
    kiem_tra_dong_quat();

    // 2) Update controls
    xu_ly_logic_mai();
    xu_ly_quat();
    xu_ly_den();

    if (che_do_may_bom_nuoc == 1)
    {
        xu_ly_may_bom_theo_thoi_tiet_va_dat();
    }
    else
    {
        if (trang_thai_may_bom_nuoc == 1)
        {
            digitalWrite(RELAY_MAYBOM_NUOC, HIGH);
        }
        else
        {
            digitalWrite(RELAY_MAYBOM_NUOC, LOW);
        }
    }

    if (trang_thai_may_bom_phan == 1)
    {
        digitalWrite(RELAY_MAYBOM_PHAN, HIGH);
    }
    else
    {
        digitalWrite(RELAY_MAYBOM_PHAN, LOW);
    }

    xu_ly_rem();

    in_trang_thai();

    delay(10);
}
