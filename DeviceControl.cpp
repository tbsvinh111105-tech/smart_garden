#include "DeviceControl.h"
#include "Sensors.h"
#include "Utils.h"

void step_servo_towards(int targetAngle)
{
    if (canh_bao_mai == 1)
    {
        return;
    }
    if (goc_hien_tai == targetAngle)
    {
        return;
    }

    unsigned long now = millis();
    if (now - lastServoStep < SERVO_STEP_MS)
    {
        return;
    }
    lastServoStep = now;

    if (goc_hien_tai < targetAngle)
    {
        goc_hien_tai = goc_hien_tai + 1;
    }
    else if (goc_hien_tai > targetAngle)
    {
        goc_hien_tai = goc_hien_tai - 1;
    }

    pcaServoWrite(PCA_SERVO_LEFT_CH, goc_hien_tai);
    pcaServoWrite(PCA_SERVO_RIGHT_CH, 180 - goc_hien_tai);
}

void xu_ly_logic_mai()
{
    if (canh_bao_mai == 1)
    {
        return;
    }

    if (che_do_mai == 0)
    {
        if (trang_thai_mai == 0)
        {
            step_servo_towards(170); // đóng
        }
        else
        {
            step_servo_towards(110); // mở
        }
        return;
    }

    if (trang_thai_troi == "MUA LON")
    {
        step_servo_towards(170);
    }
    else if (trang_thai_troi == "MUA NHE")
    {
        if (dat_am == false)
        {
            step_servo_towards(110);
        }
        else
        {
            step_servo_towards(170);
        }
    }
    else
    {
        if (nhiet_do > NGUONG_NHIETDO || do_am > NGUONG_DOAM)
        {
            step_servo_towards(110);
        }
        else
        {
            step_servo_towards(170);
        }
    }
}

void xu_ly_may_bom_theo_thoi_tiet_va_dat()
{
    String ttTroi = trang_thai_troi;
    bool isDatKho = !dat_am;
    bool pump_on = false;

    if (ttTroi == "TROI TANH")
    {
        if (isDatKho == true)
        {
            pump_on = true;
            Blynk.virtualWrite(V8, "Bơm: ON (Trời khô, đất khô)");
        }
        else
        {
            pump_on = false;
            Blynk.virtualWrite(V8, "Bơm: OFF (Trời khô, đất ẩm)");
        }
    }
    else
    {
        pump_on = false;
        Blynk.virtualWrite(V8, "Trời mưa -> Tắt bơm");
    }

    if (pump_on == true)
    {
        digitalWrite(RELAY_MAYBOM_NUOC, HIGH);
    }
    else
    {
        digitalWrite(RELAY_MAYBOM_NUOC, LOW);
    }
}

void xu_ly_quat()
{
    bool relay_state = false;
    if (che_do_quat == 1)
    {
        if ((nhiet_do > NGUONG_NHIETDO) || (do_am > NGUONG_DOAM))
        {
            if (loi_quat == false)
            {
                relay_state = true;
            }
            else
            {
                relay_state = false;
            }
        }
        else
        {
            relay_state = false;
        }
    }
    else
    {
        if (dieu_khien_quat == 1)
        {
            if (loi_quat == false)
            {
                relay_state = true;
            }
            else
            {
                relay_state = false;
            }
        }
        else
        {
            relay_state = false;
        }
    }

    if (relay_state == true)
    {
        digitalWrite(RELAY_QUAT, HIGH);
    }
    else
    {
        digitalWrite(RELAY_QUAT, LOW);
    }
}

void xu_ly_den()
{
    bool relay_state = false;
    if (che_do_den == 1)
    {
        if (nhiet_do < NGUONG_NHIETDO_SUOI)
        {
            relay_state = true;
        }
        else
        {
            relay_state = false;
        }
    }
    else
    {
        if (trang_thai_den == 1)
        {
            relay_state = true;
        }
        else
        {
            relay_state = false;
        }
    }

    if (relay_state == true)
    {
        digitalWrite(RELAY_DEN, HIGH);
    }
    else
    {
        digitalWrite(RELAY_DEN, LOW);
    }
}

void morem()
{
    digitalWrite(RELAY_REM, HIGH);
    digitalWrite(L298N_IN1, LOW);
    digitalWrite(L298N_IN2, HIGH);
    analogWrite(L298N_ENA, 130);
    motorStartTime = millis();
    motorRunning = true;
    trang_thai_rem = 1;
}

void dongrem()
{
    digitalWrite(RELAY_REM, HIGH);
    digitalWrite(L298N_IN1, HIGH);
    digitalWrite(L298N_IN2, LOW);
    analogWrite(L298N_ENA, 130);
    motorStartTime = millis();
    motorRunning = true;
    trang_thai_rem = 0;
}

void dungrem()
{
    digitalWrite(L298N_IN1, LOW);
    digitalWrite(L298N_IN2, LOW);
    digitalWrite(L298N_ENA, LOW);
    digitalWrite(RELAY_REM, LOW);
    motorRunning = false;
}

float khoangcach()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    float duration = pulseIn(ECHO_PIN, HIGH);
    float distance = (duration * 0.0343) / 2.0;
    return distance;
}

void dieu_khien_motor_rem()
{
    // # PHẦN 1: KIỂM TRA DỪNG MOTOR ĐANG CHẠY
    if (motorRunning == true)
    {
        unsigned long timeRunning = millis() - motorStartTime;
        int targetDuration = THOI_GIAN_CHAY_TOI_DA;

        // A. KIỂM TRA TIMEOUT AN TOÀN (Motor chạy quá lâu)
        if (timeRunning > targetDuration)
        {
            dungrem();
            Serial.println("Canh bao: Motor da het thoi gian chay (TIMEOUT)!");
            return;
        }

        // B. BẢO VỆ CHỐNG DỪNG TỨC THÌ (Bỏ qua đọc cảm biến trong 500ms đầu)
        if (timeRunning < THOI_GIAN_BAO_VE_NHIEU)
        {
            return;
        }

        // C. LOGIC DỪNG THEO KHOẢNG CÁCH
        float kc = khoangcach();

        if (trang_thai_rem == 0) // Mục tiêu là ĐÓNG
        {
            if (kc < 5)
            {
                dungrem();
                rem_dang_dong = true;
                Serial.print("Motor Dừng: Đã Đóng hoàn toàn (kc=");
                Serial.print(kc);
                Serial.println(")");
                return;
            }
        }
        else if (trang_thai_rem == 1) // Mục tiêu là MỞ
        {
            if (kc > 27)
            {
                dungrem();
                rem_dang_dong = false;
                Serial.print("Motor Dừng: Đã Mở hoàn toàn (kc=");
                Serial.print(kc);
                Serial.println(")");
                return;
            }
        }
        return;
    }

    // # PHẦN 2: KÍCH HOẠT MOTOR
    if (che_do_rem == 0) // Manual
    {
        if ((trang_thai_rem == 1) && (rem_dang_dong == true))
        {
            morem();
        }
        if ((trang_thai_rem == 0) && (rem_dang_dong == false))
        {
            dongrem();
        }
    }
    else // Auto
    {
        int as = doc_anh_sang();

        // Ánh sáng thấp -> Đóng rèm
        if (as < NGUONG_ANH_DONG)
        {
            if ((rem_dang_dong == false) && (motorRunning == false))
            {
                dongrem();
            }
        }

        // Ánh sáng cao -> Mở rèm
        if (as >= NGUONG_ANH_MO)
        {
            if ((rem_dang_dong == true) && (motorRunning == false))
            {
                morem();
            }
        }
    }
}

void xu_ly_rem()
{
    dieu_khien_motor_rem();
}
