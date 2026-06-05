#include "Debug.h"
#include "DeviceControl.h"

void in_trang_thai()
{
    unsigned long now = millis();
    if (now - lastPrint < PRINT_INTERVAL)
    {
        return;
    }
    lastPrint = now;

    Serial.println("==================================");
    Serial.print("Nhiet do: ");
    Serial.println(nhiet_do);
    Serial.print("Do am: ");
    Serial.println(do_am);
    Serial.print("Troi: ");
    Serial.println(trang_thai_troi);
    Serial.print("Dat am: ");
    Serial.println(val);
    Serial.print("Goc hien tai: ");
    Serial.println(goc_hien_tai);
    Serial.print("Dong trai A: ");
    Serial.println(abs(dong_trai));
    Serial.print("Dong phai A: ");
    Serial.println(abs(dong_phai));
    Serial.print("Dong quat A (Pin 25 - ADC2): ");
    Serial.println(abs(dong_quat));
    Serial.print("Canh bao mai: ");
    Serial.println(canh_bao_mai);
    Serial.print("Loi Quat: ");
    Serial.println(loi_quat ? "YES" : "NO");
    Serial.print("Trang thai Den (Pin 12): ");
    Serial.println(digitalRead(RELAY_DEN) == HIGH ? "ON" : "OFF");
    Serial.print("Trang thai Bom Phan (Pin 5): ");
    Serial.println(digitalRead(RELAY_MAYBOM_PHAN) == HIGH ? "ON" : "OFF");

    Serial.println("--- REM CUA (Pins RELAY_REM, L298N_IN1, L298N_IN2) ---");
    Serial.print("Khoang cach rem: ");
    Serial.println(khoangcach());
    Serial.print("Thoi gian chay: ");
    Serial.println(motorRunning ? String(millis() - motorStartTime) + " ms" : "OFF");
    Serial.print("Gia tri AS (cached): ");
    Serial.println(gia_tri_anh_sang);
    Serial.print("Che do Rem (0=Manual / 1=Auto): ");
    Serial.println(che_do_rem ? 1 : 0);
    Serial.print("MotorRunning: ");
    Serial.println(motorRunning ? "YES" : "NO");
    Serial.print("Rem dang dong (Trang thai vat ly): ");
    Serial.println(rem_dang_dong ? "DONG" : "MO");
    Serial.print("Trang thai rem (muc tieu): ");
    Serial.println(trang_thai_rem ? 1 : 0);
    Serial.println("==================================");
}
