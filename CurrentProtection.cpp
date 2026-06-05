#include "CurrentProtection.h"
#include "Utils.h"

bool kiem_tra_dong_servo()
{
    unsigned long now = millis();
    if (now - lastDongCheck < DONG_CHECK_INTERVAL)
    {
        if (canh_bao_mai == 1)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    lastDongCheck = now;

    float raw_trai = cambientrai.getCurrentDC();
    float raw_phai = cambienphai.getCurrentDC();
    float raw_quat = cambienquat.getCurrentDC();

    if (avg_initialized == false)
    {
        avg_init();
    }

    avg_add_sample(raw_trai, raw_phai, raw_quat);

    dong_trai = abs(avg_get_trai());
    dong_phai = abs(avg_get_phai());
    dong_quat = abs(avg_get_quat());
    Blynk.virtualWrite(V4, dong_quat);

    if (abs(dong_trai) > NGUONG_DONG_AMP)
    {
        if (canh_bao_mai == 0)
        {
            Serial.println("Canh bao: dong servo vuot nguong -> ngat servo va chuyen sang che do thu cong");
            pca.setPWM(PCA_SERVO_LEFT_CH, 0, 0);
            pca.setPWM(PCA_SERVO_RIGHT_CH, 0, 0);
            che_do_mai = 0;
            canh_bao_mai = 1;
            Blynk.virtualWrite(V0, che_do_mai);
        }
    }
    else
    {
        if (canh_bao_mai == 1)
        {
            canh_bao_mai = 0;
            Serial.println("Dong servo on dinh tro lai, canh_bao_mai clear.");
        }
    }

    if (canh_bao_mai == 1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool kiem_tra_dong_quat()
{
    if (dong_quat > NGUONG_DONG_QUAT)
    {
        if (loi_quat == false)
        {
            Serial.println("Canh bao: dong quat vuot nguong -> tat quat de bao ve");
            digitalWrite(RELAY_QUAT, LOW);
            loi_quat = true;
            che_do_quat = 0;
            dieu_khien_quat = 0;
            Blynk.virtualWrite(V3, 0);
        }
        return true;
    }
    else
    {
        if (loi_quat == true)
        {
            loi_quat = false;
            Serial.println("Quạt: Lỗi cleared do dòng trở lại bình thường.");
        }
        return false;
    }
}
