# Known Issues and Improvement Ideas

This file is intentionally included to show engineering judgment during code review.

## Known issues / review notes

1. **Blynk V8 is used for more than one purpose.**
   - `gui_du_lieu_len_blynk()` writes temperature to V8.
   - `xu_ly_may_bom_theo_thoi_tiet_va_dat()` also writes pump status messages to V8.
   - Suggested fix: keep V8 for temperature and move pump status to a dedicated virtual pin such as V11.

2. **Servo current protection currently focuses on left servo current.**
   - Right servo current is measured and reported, but roof warning logic checks only `dong_trai`.
   - Suggested fix: trigger protection if either left or right servo current exceeds threshold.

3. **`pulseIn()` has no timeout.**
   - Without a timeout, ultrasonic reads can block longer than expected.
   - Suggested fix: use `pulseIn(ECHO_PIN, HIGH, timeoutMicros)`.

4. **Thresholds are hard-coded.**
   - Current thresholds are in `Config.h`.
   - Suggested improvement: expose thresholds in Blynk or store calibrated values in non-volatile memory.

5. **No automated hardware-in-the-loop tests.**
   - Current testing is manual.
   - Suggested improvement: add mocked unit tests for pure logic functions after separating hardware calls.

## Future improvements

- Add OTA firmware updates.
- Add persistent configuration storage.
- Add sensor calibration screen in Blynk.
- Add fault event logging.
- Add diagrams/photos in `docs/assets/`.
- Add enclosure and PCB documentation.
