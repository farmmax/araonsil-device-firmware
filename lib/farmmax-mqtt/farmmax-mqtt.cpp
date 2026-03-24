#include "farmmax-mqtt.h"

FarmmaxMQTT::FarmmaxMQTT(const char* deviceType, const char* deviceId)
    : _mqttClient(_wifiClient),
      _deviceType(deviceType),
      _deviceId(deviceId),
      _brokerPort(MQTT_DEFAULT_PORT),
      _lastReconnectAttempt(0),
      _startTime(0) {}

void FarmmaxMQTT::begin(const char* ssid, const char* password,
                         const char* brokerHost, uint16_t brokerPort) {
    _ssid = ssid;
    _password = password;
    _brokerHost = brokerHost;
    _brokerPort = brokerPort;
    _startTime = millis();

    _connectWiFi();
    _mqttClient.setServer(_brokerHost, _brokerPort);
}

void FarmmaxMQTT::loop() {
    // WiFi 재연결
    if (WiFi.status() != WL_CONNECTED) {
        _connectWiFi();
        return;
    }

    // MQTT 재연결
    if (!_mqttClient.connected()) {
        unsigned long now = millis();
        if (now - _lastReconnectAttempt > MQTT_RECONNECT_INTERVAL) {
            _lastReconnectAttempt = now;
            if (_reconnectMQTT()) {
                _lastReconnectAttempt = 0;
            }
        }
        return;
    }

    _mqttClient.loop();
}

bool FarmmaxMQTT::isConnected() {
    return _mqttClient.connected();
}

String FarmmaxMQTT::buildTopic(const char* channel) {
    // 아라온실 4단계: device/{type}/{id}/{channel}
    String topic = "device/";
    topic += _deviceType;
    topic += "/";
    topic += _deviceId;
    topic += "/";
    topic += channel;
    return topic;
}

bool FarmmaxMQTT::publish(const char* channel, const char* payload) {
    if (!_mqttClient.connected()) return false;
    String topic = buildTopic(channel);
    return _mqttClient.publish(topic.c_str(), payload);
}

void FarmmaxMQTT::onMessage(MQTT_CALLBACK_SIGNATURE) {
    _mqttClient.setCallback(callback);
}

bool FarmmaxMQTT::subscribe(const char* channel) {
    if (!_mqttClient.connected()) return false;
    String topic = buildTopic(channel);
    return _mqttClient.subscribe(topic.c_str());
}

int FarmmaxMQTT::getRSSI() {
    return WiFi.RSSI();
}

String FarmmaxMQTT::getIP() {
    return WiFi.localIP().toString();
}

unsigned long FarmmaxMQTT::getUptime() {
    return (millis() - _startTime) / 1000;
}

void FarmmaxMQTT::_connectWiFi() {
    Serial.print("[WiFi] Connecting to ");
    Serial.println(_ssid);

    WiFi.mode(WIFI_STA);
    WiFi.begin(_ssid, _password);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println();
        Serial.print("[WiFi] Connected, IP: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println();
        Serial.println("[WiFi] Connection failed, will retry...");
    }
}

bool FarmmaxMQTT::_reconnectMQTT() {
    String clientId = "farmmax-";
    clientId += _deviceId;

    Serial.print("[MQTT] Connecting to ");
    Serial.print(_brokerHost);
    Serial.print(":");
    Serial.println(_brokerPort);

    if (_mqttClient.connect(clientId.c_str())) {
        Serial.println("[MQTT] Connected");

        // manifest 발행 (PnP)
        String manifest = "{\"type\":\"";
        manifest += _deviceType;
        manifest += "\",\"id\":\"";
        manifest += _deviceId;
        manifest += "\",\"ip\":\"";
        manifest += getIP();
        manifest += "\"}";
        publish("public", manifest.c_str());

        return true;
    }

    Serial.print("[MQTT] Failed, rc=");
    Serial.println(_mqttClient.state());
    return false;
}
