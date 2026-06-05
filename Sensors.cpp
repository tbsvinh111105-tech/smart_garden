#include "Sensors.h"

void cap_nhat_cam_bien_mua()
{
    unsigned long now = millis();
    if (now - lastMua < MUA_INTERVAL)
    {
        return;
    }
    lastMua = now;

    gia_tri_mua = analogRead(CAMBIENMUA);

    if (gia_tri_mua < NGUONG_MUALON)
    {
        trang_thai_troi = "MUA LON";
    }
    else
    {
        if (gia_tri_mua < NGUONG_MUA)
        {
            trang_thai_troi = "MUA NHE";
        }
        else
        {
            trang_thai_troi = "TROI TANH";
        }
    }
}

void cap_nhat_nhiet_do_do_am()
{
    unsigned long now = millis();
    if (now - lastDHT < DHT_INTERVAL)
    {
        return;
    }
    lastDHT = now;

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (!isnan(t) && !isnan(h))
    {
        nhiet_do = t;
        do_am = h;
    }
    else
    {
        Serial.println("Canh bao: doc DHT bi loi (NaN)");
    }
}

void cap_nhat_do_am_dat()
{
    unsigned long now = millis();
    if (now - lastDat < DAT_INTERVAL)
    {
        return;
    }
    lastDat = now;

    val = analogRead(CAMBIENDAT);
    if (val < 3000)
    {
        dat_am = true;
    }
    else
    {
        dat_am = false;
    }
}

void cap_nhat_cam_bien_anh_sang()
{
    unsigned long now = millis();
    if (now - lastAS < AS_INTERVAL)
    {
        return;
    }
    lastAS = now;
    gia_tri_anh_sang = analogRead(CAM_BIEN_ANH_SANG);
}

int doc_anh_sang()
{
    unsigned long now = millis();
    if (now - lastAS > AS_INTERVAL)
    {
        cap_nhat_cam_bien_anh_sang();
    }
    return gia_tri_anh_sang;
}
