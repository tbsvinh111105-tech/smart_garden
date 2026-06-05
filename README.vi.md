# Hệ thống Vườn thông minh & Rèm thông minh dùng ESP32

Đây là project firmware IoT cho **ESP32**, dùng để điều khiển vườn thông minh và rèm cửa thông minh. Project được tách module rõ ràng để dễ đọc code, dễ demo với nhà tuyển dụng, và an toàn hơn khi đưa lên GitHub vì không commit WiFi/Blynk token thật.

## Điểm nổi bật

- Điều khiển và giám sát qua **Blynk**.
- Tự động xử lý mái che theo mưa, độ ẩm đất, nhiệt độ và độ ẩm không khí.
- Điều khiển servo qua **PCA9685**.
- Điều khiển quạt, bơm nước, bơm phân và đèn/sưởi bằng relay.
- Module rèm cửa dùng cảm biến ánh sáng, cảm biến siêu âm và driver L298N.
- Bảo vệ dòng cho servo/quạt bằng cảm biến **ACS712** và trung bình trượt.
- Tách cấu hình nhạy cảm sang `Secrets.h`, không đẩy lên GitHub.

## Cách chạy nhanh

1. Copy `Secrets.example.h` thành `Secrets.h`.
2. Điền WiFi SSID, WiFi password và Blynk token thật vào `Secrets.h`.
3. Mở `VuonThongMinh.ino` bằng Arduino IDE.
4. Chọn board ESP32.
5. Cài thư viện: Blynk, Adafruit PWM Servo Driver, ACS712, DHT sensor library.
6. Upload code và mở Serial Monitor baud `115200`.

## Cấu trúc repo

```text
VuonThongMinh.ino          File chính, setup() và loop()
Config.h                   Chân pin, ngưỡng, thời gian, fallback cấu hình
Secrets.example.h          File mẫu, copy thành Secrets.h để nhập token thật
Globals.h/.cpp             Biến toàn cục và object phần cứng
Sensors.h/.cpp             Đọc cảm biến
DeviceControl.h/.cpp       Logic điều khiển mái, bơm, quạt, đèn, rèm
CurrentProtection.h/.cpp   Bảo vệ dòng điện
BlynkHandlers.h/.cpp       Đồng bộ dữ liệu và callback Blynk
Utils.h/.cpp               Hàm tiện ích servo và trung bình trượt
Debug.h/.cpp               In trạng thái ra Serial Monitor
hardware/                  Pin map, BOM, virtual pin map
docs/                      Tài liệu kỹ thuật và ghi chú phỏng vấn
```

## Gợi ý khi nộp cho nhà tuyển dụng

- Đưa link GitHub kèm một đoạn mô tả ngắn: “ESP32 IoT smart garden system with modular embedded C++, Blynk dashboard, current protection, and automatic/manual control modes.”
- Nếu có video demo, thêm link vào phần `README.md`.
- Nếu có ảnh mạch thực tế, đặt vào `docs/assets/` và cập nhật README.

## License

MIT License.
