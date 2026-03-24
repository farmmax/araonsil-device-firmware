#ifndef FARMMAX_MQTT_H
#define FARMMAX_MQTT_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// MQTT 브로커 기본값 (RPi5 Aedes)
#define MQTT_DEFAULT_PORT 16300
#define MQTT_RECONNECT_INTERVAL 5000
#define MQTT_STATUS_INTERVAL 3000

// 토픽 최대 길이
#define TOPIC_MAX_LEN 128

class FarmmaxMQTT {
public:
    FarmmaxMQTT(const char* deviceType, const char* deviceId);

    // 초기화
    void begin(const char* ssid, const char* password,
               const char* brokerHost, uint16_t brokerPort = MQTT_DEFAULT_PORT);

    // 메인 루프에서 호출
    void loop();

    // 연결 상태
    bool isConnected();

    // 토픽 빌더 (아라온실 4단계: device/{type}/{id}/{channel})
    String buildTopic(const char* channel);

    // 발행
    bool publish(const char* channel, const char* payload);

    // 구독 콜백 등록
    void onMessage(MQTT_CALLBACK_SIGNATURE);

    // 구독
    bool subscribe(const char* channel);

    // WiFi 정보
    int getRSSI();
    String getIP();
    unsigned long getUptime();

private:
    WiFiClient _wifiClient;
    PubSubClient _mqttClient;

    const char* _deviceType;
    const char* _deviceId;
    const char* _ssid;
    const char* _password;
    const char* _brokerHost;
    uint16_t _brokerPort;

    unsigned long _lastReconnectAttempt;
    unsigned long _startTime;

    void _connectWiFi();
    bool _reconnectMQTT();
};

#endif
