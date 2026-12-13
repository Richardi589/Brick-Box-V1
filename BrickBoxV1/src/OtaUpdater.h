#ifndef OTA_UPDATER_H
#define OTA_UPDATER_H

#include <Arduino.h>
#include <ArduinoOTA.h>
#include "RGBLed.h"

class OtaUpdater {
public:
    void begin(const char* hostname = "brick-box") {
        if (started_) return;

        ArduinoOTA.setPort(3232);
        ArduinoOTA.setHostname(hostname);
        ArduinoOTA.setMdnsEnabled(false); // Отключаем mDNS в режиме точки доступа, чтобы не тормозить ответ на 192.168.4.1

        ArduinoOTA.onStart([]() {
            setRGB(64, 48, 0); // Жёлтый: начало прошивки
        });

        ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
            (void)progress;
            (void)total;
            static bool toggle = false;
            static uint32_t lastBlink = 0;
            uint32_t now = millis();
            if (now - lastBlink >= 80) {
                lastBlink = now;
                toggle = !toggle;
                if (toggle) setRGB(64, 48, 0); // Мигание жёлтым во время загрузки
                else        setRGB(0, 0, 0);
            }
        });

        ArduinoOTA.onEnd([]() {
            setRGB(0, 64, 0); // Зелёный: прошивка успешно завершена
            delay(200);
        });

        ArduinoOTA.onError([](ota_error_t error) {
            (void)error;
            setRGB(64, 0, 0); // Красный: ошибка обновления
        });

        ArduinoOTA.begin();
        started_ = true;
    }

    void handle() {
        if (started_) {
            ArduinoOTA.handle();
        }
    }

private:
    bool started_ = false;
};

static OtaUpdater otaUpdater;

#define ENABLE_WIFI_OTA

#endif