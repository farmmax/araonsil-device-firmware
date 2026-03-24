/**
 * araonsil-device-firmware / relay-2ch
 *
 * ESP32 2CH 릴레이 제어 펌웨어
 * - MQTT 브로커: RPi5 Aedes (TCP 16300)
 * - 릴레이: Active LOW (SRD-05VDC-SL-C)
 * - GPIO: CH1=26(환풍기), CH2=27(관수)
 * - 토픽: device/com.farmmax.relay/esp32-001/{status|control|public}
 */

#include <Arduino.h>
#include <ArduinoJson.h>
#include "farmmax-mqtt.h"
#include "config.h"

// ── 릴레이 핀 (Active LOW: LOW=ON, HIGH=OFF) ──
#define RELAY_CH1 26  // 환풍기
#define RELAY_CH2 27  // 관수
#define NUM_CHANNELS 2

const int relayPins[NUM_CHANNELS] = { RELAY_CH1, RELAY_CH2 };
bool relayState[NUM_CHANNELS] = { false, false };

// ── MQTT ──
FarmmaxMQTT mqtt(DEVICE_TYPE, DEVICE_ID);
unsigned long lastStatusPublish = 0;

// ── 릴레이 제어 ──
void setRelay(int channel, bool state) {
    if (channel < 0 || channel >= NUM_CHANNELS) return;

    relayState[channel] = state;
    // Active LOW 반전: state=true → LOW(ON), state=false → HIGH(OFF)
    digitalWrite(relayPins[channel], state ? LOW : HIGH);

    Serial.printf("[Relay] CH%d → %s\n", channel + 1, state ? "ON" : "OFF");
}

// ── MQTT 메시지 수신 ──
void onMqttMessage(char* topic, byte* payload, unsigned int length) {
    // control 토픽만 처리
    String controlTopic = mqtt.buildTopic("control");
    if (String(topic) != controlTopic) return;

    // JSON 파싱: {"channel": 1, "state": true}
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, payload, length);
    if (err) {
        Serial.printf("[MQTT] JSON parse error: %s\n", err.c_str());
        return;
    }

    int channel = doc["channel"].as<int>() - 1;  // 1-based → 0-based
    bool state = doc["state"].as<bool>();

    setRelay(channel, state);
}

// ── status 발행 (3초 주기) ──
void publishStatus() {
    JsonDocument doc;
    doc["ch1"] = relayState[0];
    doc["ch2"] = relayState[1];
    doc["uptime"] = mqtt.getUptime();
    doc["rssi"] = mqtt.getRSSI();
    doc["ip"] = mqtt.getIP();

    char buffer[256];
    serializeJson(doc, buffer);
    mqtt.publish("status", buffer);
}

// ── Setup ──
void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("=== araonsil relay-2ch v0.1.0 ===");

    // 릴레이 핀 초기화 (OFF = HIGH for Active LOW)
    for (int i = 0; i < NUM_CHANNELS; i++) {
        pinMode(relayPins[i], OUTPUT);
        digitalWrite(relayPins[i], HIGH);  // 초기 OFF
    }

    // MQTT 시작
    mqtt.begin(WIFI_SSID, WIFI_PASS, MQTT_HOST, MQTT_PORT);
    mqtt.onMessage(onMqttMessage);
}

// ── Loop ──
void loop() {
    mqtt.loop();

    if (!mqtt.isConnected()) return;

    // 최초 연결 시 control 구독
    static bool subscribed = false;
    if (!subscribed) {
        mqtt.subscribe("control");
        subscribed = true;
        Serial.println("[MQTT] Subscribed to control topic");
    }

    // 3초 주기 status 발행
    unsigned long now = millis();
    if (now - lastStatusPublish >= MQTT_STATUS_INTERVAL) {
        lastStatusPublish = now;
        publishStatus();
    }
}
