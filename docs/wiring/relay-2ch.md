# ESP32 2CH 릴레이 배선도

## 하드웨어

- ESP32 WROOM devkit
- 2CH 릴레이 모듈 (SRD-05VDC-SL-C, Active LOW)
- 브레드보드 + 점퍼선

## 배선

| ESP32 | 릴레이 모듈 | 용도 |
|-------|-----------|------|
| GPIO 26 | IN1 | CH1 (환풍기) |
| GPIO 27 | IN2 | CH2 (관수) |
| VIN (5V) | VCC | 전원 |
| GND | GND | 공통 접지 |

## 주의사항

- **Active LOW**: `LOW` = 릴레이 ON, `HIGH` = 릴레이 OFF (코드에서 반전 처리됨)
- **GPIO 선택**: 26, 27은 부팅 시 간섭 없는 안전 핀
- **사용 금지 핀**: GPIO 0, 2, 12, 15 (부팅 모드에 영향)
- VIN(5V)으로 릴레이 전원 공급. 3.3V로는 릴레이 구동 불가

## MQTT 토픽

```
device/com.farmmax.relay/esp32-001/status   ← ESP32 발행 (3초 주기)
device/com.farmmax.relay/esp32-001/control  ← ESP32 구독 (제어 수신)
device/com.farmmax.relay/esp32-001/public   ← ESP32 발행 (manifest)
```
