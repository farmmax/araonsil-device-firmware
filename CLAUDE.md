# araonsil-device-firmware — CLAUDE.md

> ESP32 기반 엣지 디바이스 펌웨어 (farmmax org 5번째 레포)

## 프로젝트 개요

- **역할**: 아라온실 "팔다리" — ESP32 릴레이/센서 제어 펌웨어
- **뇌**: RPi5 araonsil-edge-server (Node.js)
- **신경**: MQTT (Aedes 브로커, TCP 16300)
- **스택**: C++ / Arduino Framework / PlatformIO

## 디렉토리 구조

```
lib/                    공통 라이브러리
  farmmax-mqtt/         MQTT 연결·토픽·재연결
actuators/              구동기류
  relay-2ch/            2CH 릴레이 (첫 번째 디바이스)
sensors/                센서류 (추후)
monitors/               모니터링류 (추후)
docs/wiring/            배선도
```

## 빌드 & 업로드

```bash
# relay-2ch 빌드
cd actuators/relay-2ch
pio run

# USB 업로드 (최초 1회, 영호)
pio run --target upload

# OTA 업로드 (이후, 클코)
pio run --target upload --upload-port [ESP32_IP]
```

## 설정

각 디바이스의 `src/config.h.example`을 `src/config.h`로 복사 후 수정.
`config.h`는 WiFi/MQTT 크레덴셜 포함 → **Git에 올리지 않음**.

## MQTT 토픽 규칙 (아라온실 4단계)

```
device/{type}/{id}/status    디바이스 → 서버 (상태, 3초 주기)
device/{type}/{id}/control   서버 → 디바이스 (제어 명령)
device/{type}/{id}/public    디바이스 → 서버 (manifest, PnP)
```

## 핵심 원칙

1. ESP32는 **판단 없이 명령만 실행** (안전 인터록은 서버/PLC 담당)
2. Active LOW 릴레이 주의 — 코드 내 반전 처리
3. GPIO 0, 2, 12, 15는 부팅 간섭 → 릴레이 사용 금지
4. 공통 로직은 `lib/farmmax-mqtt/`에 집중
5. 시크릿(`config.h`)은 절대 커밋 금지

## 관련 레포

| 레포 | 역할 |
|------|------|
| araonsil-edge-server | 엣지 서버 (뇌) |
| araonsil-ui | 웹 UI |
| araonsil-plc-bridge | PLC 브릿지 |
| araonsil-docs | 프로젝트 문서 |
