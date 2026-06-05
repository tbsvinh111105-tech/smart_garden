#include "BlynkHandlers.h"

void gui_du_lieu_len_blynk()
{
    Blynk.virtualWrite(V14, dat_am ? 1 : 0);
    Blynk.virtualWrite(V8, nhiet_do);
    Blynk.virtualWrite(V12, do_am);
    Blynk.virtualWrite(V10, trang_thai_troi);

    Blynk.virtualWrite(V0, che_do_mai);
    Blynk.virtualWrite(V1, trang_thai_mai);

    Blynk.virtualWrite(V2, che_do_quat);
    Blynk.virtualWrite(V3, dieu_khien_quat);

    Blynk.virtualWrite(V5, che_do_may_bom_nuoc);
    Blynk.virtualWrite(V9, che_do_den);
    Blynk.virtualWrite(V13, trang_thai_den);

    Blynk.virtualWrite(V6, (digitalRead(RELAY_MAYBOM_NUOC) == HIGH) ? 1 : 0);
    Blynk.virtualWrite(V7, (digitalRead(RELAY_MAYBOM_PHAN) == HIGH) ? 1 : 0);
}

void gui_dong_len_blynk()
{
    Blynk.virtualWrite(V17, dong_trai);
    Blynk.virtualWrite(V18, dong_phai);
}

BLYNK_CONNECTED()
{
    Serial.println("Dang ket noi Blynk -> syncAll()");
    Blynk.syncAll();
    gui_du_lieu_len_blynk();
}

BLYNK_WRITE(V0)
{
    int new_mode = param.asInt();
    Serial.print("Blynk: che_do_mai = ");
    Serial.println(new_mode);
    if ((new_mode == 1) && (canh_bao_mai == 1))
    {
        che_do_mai = 0;
        Blynk.virtualWrite(V0, che_do_mai);
        Serial.println("Khong the bat AUTO cho mai vi co canh bao.");
    }
    else
    {
        che_do_mai = new_mode;
    }
}

BLYNK_WRITE(V1)
{
    int val = param.asInt();
    Serial.print("Blynk: trang_thai_mai = ");
    Serial.println(val);
    if (che_do_mai == 1)
    {
        Blynk.virtualWrite(V1, trang_thai_mai);
        Serial.println("Tu choi thay doi thu cong vi mai dang o che do AUTO.");
    }
    else
    {
        trang_thai_mai = val;
        if (canh_bao_mai == 1)
        {
            canh_bao_mai = 0;
            Blynk.virtualWrite(V0, 0);
            che_do_mai = 0;
            Serial.println("Nguoi dung can thiep manual -> Da clear canh bao mai.");
        }
    }
}

BLYNK_WRITE(V2)
{
    int new_mode = param.asInt();
    Serial.print("Blynk: che_do_quat = ");
    Serial.println(new_mode);
    if ((new_mode == 1) && (loi_quat == true))
    {
        che_do_quat = 0;
        Blynk.virtualWrite(V2, che_do_quat);
        Serial.println("Khong the bat AUTO cho quat vi dang co loi.");
    }
    else
    {
        che_do_quat = new_mode;
    }
}

BLYNK_WRITE(V3)
{
    int val = param.asInt();
    if (che_do_quat == 1)
    {
        Blynk.virtualWrite(V3, dieu_khien_quat);
        Serial.println("Tu choi dieu khien quat thu cong vi dang o che do AUTO.");
    }
    else
    {
        dieu_khien_quat = val;
        Serial.print("Blynk: dieu_khien_quat = ");
        Serial.println(dieu_khien_quat);
    }
}

BLYNK_WRITE(V5)
{
    che_do_may_bom_nuoc = param.asInt();
    Serial.print("Blynk: che_do_may_bom_nuoc = ");
    Serial.println(che_do_may_bom_nuoc);
}

BLYNK_WRITE(V6)
{
    int val = param.asInt();
    if (che_do_may_bom_nuoc == 1)
    {
        Blynk.virtualWrite(V6, (digitalRead(RELAY_MAYBOM_NUOC) == HIGH) ? 1 : 0);
        trang_thai_may_bom_nuoc = (digitalRead(RELAY_MAYBOM_NUOC) == HIGH) ? 1 : 0;
        Serial.println("Tu choi dieu khien bom nuoc thu cong vi dang o che do AUTO.");
    }
    else
    {
        trang_thai_may_bom_nuoc = val;
        Serial.print("Blynk: trang_thai_may_bom_nuoc (manual target) = ");
        Serial.println(trang_thai_may_bom_nuoc);
    }
}

BLYNK_WRITE(V7)
{
    trang_thai_may_bom_phan = param.asInt();
    Serial.print("Blynk: trang_thai_may_bom_phan = ");
    Serial.println(trang_thai_may_bom_phan);
}

BLYNK_WRITE(V9)
{
    che_do_den = param.asInt();
    Serial.print("Blynk: che_do_den = ");
    Serial.println(che_do_den);
}

BLYNK_WRITE(V13)
{
    int val = param.asInt();
    if (che_do_den == 1)
    {
        Blynk.virtualWrite(V13, (digitalRead(RELAY_DEN) == HIGH) ? 1 : 0);
        trang_thai_den = (digitalRead(RELAY_DEN) == HIGH) ? 1 : 0;
        Serial.println("Tu choi dieu khien den thu cong vi dang o che do AUTO.");
    }
    else
    {
        trang_thai_den = val;
        Serial.print("Blynk: trang_thai_den (manual target) = ");
        Serial.println(trang_thai_den);
    }
}

BLYNK_WRITE(V15)
{
    che_do_rem = param.asInt();
}

BLYNK_WRITE(V16)
{
    trang_thai_rem = param.asInt();
}
