#ifndef WIFI_WEB_SERVER_H
#define WIFI_WEB_SERVER_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <WebSocketsServer.h>

struct PhoneControls {
    int8_t   throttle     = 0;     // Газ/назад (-100..100)
    int8_t   steer        = 0;     // Руль / правый стик (-100..100)
    int8_t   aux1         = 0;     // Мотор M3 (-100..100)
    int8_t   aux2         = 0;     // Мотор M4 (-100..100)
    int8_t   spotTurn     = 0;     // Канал M5 (-100..100)
    bool     driveAlt     = false; // Режим 4x4 (ALT): M1..M4 синхронно от газа
    bool     horn         = false; // Флаг запроса звукового сигнала ("БИП")
    bool     centerServo1 = false; // Запрос автоматической центровки Серво 1 в 0 (1500 мкс)
    bool     centerServo2 = false; // Запрос автоматической центровки Серво 2 в 0 (1500 мкс)
    int8_t   gearDelta    = 0;     // Шаг КПП с веб-пульта: -1 (влево), +1 (вправо)
    bool     invM1 = false, invM2 = false, invM3 = false,
             invM4 = false, invM5 = false,
             geek1 = false, geek2 = false, swapped = false;
    uint32_t lastUpdate = 0;
};

class WifiWebServer {
public:
    PhoneControls state;

    void begin(const char* ssid, const char* password = nullptr);
    void loop();
    bool isConnected() const { return clientCount_ > 0; }
    void sendGearState(uint8_t stepIdx, uint8_t maxSteps, uint8_t stepDeg);

private:
    WebServer        http_{80};
    WebSocketsServer ws_{81};
    DNSServer        dns_;
    volatile uint8_t clientCount_ = 0;

    void handleLine(const String& line);
    void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length);
};

#endif
