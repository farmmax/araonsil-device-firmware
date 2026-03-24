# araonsil-device-firmware

아라온실 ESP32 디바이스 펌웨어 (PlatformIO C++)

## 구조

```
lib/farmmax-mqtt/       공통 MQTT 라이브러리
actuators/relay-2ch/    2CH 릴레이 (첫 번째 디바이스)
sensors/                센서류 (추후)
monitors/               모니터링류 (추후)
docs/wiring/            배선도
```

## 시작하기

1. [PlatformIO](https://platformio.org/) 설치 (VS Code 확장 권장)
2. `config.h.example` → `config.h`로 복사 후 WiFi/MQTT 설정 수정
3. ESP32를 USB 연결
4. `pio run --target upload`

## 아키텍처

```
RPi5 (뇌)  ←── MQTT (TCP 16300) ──→  ESP32 (팔다리)
Node.js         Aedes 브로커           Arduino C++
판단·스케줄링                          명령 실행
```

## farmmax org

| 레포 | 역할 |
|------|------|
| araonsil-edge-server | 엣지 서버 |
| araonsil-ui | 웹 UI |
| araonsil-plc-bridge | PLC 브릿지 |
| araonsil-docs | 프로젝트 문서 |
| **araonsil-device-firmware** | **ESP32 펌웨어** |
