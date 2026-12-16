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
        ArduinoOTA.setMdnsEnabled(false);

        ArduinoOTA.onStart([this]() {
            updating_ = true;
            setCpuFrequencyMhz(240); // Разгоняем CPU до 240 МГц на время OTA
            setRGB(64, 48, 0);       // Жёлтый: начало прошивки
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
                if (toggle) setRGB(64, 48, 0);
                else        setRGB(0, 0, 0);
            }
        });

        ArduinoOTA.onEnd([this]() {
            setRGB(0, 64, 0); // Зелёный: прошивка завершена
            delay(200);
            updating_ = false;
        });

        ArduinoOTA.onError([this](ota_error_t error) {
            (void)error;
            updating_ = false;
            setCpuFrequencyMhz(160); // Возвращаем 160 МГц для экономии батареи
            setRGB(64, 0, 0);        // Красный: ошибка
        });

        ArduinoOTA.begin();
        started_ = true;
    }

    void handle() {
        if (started_) {
            ArduinoOTA.handle();
        }
    }

    bool isUpdating() const { return updating_; }

private:
    bool started_  = false;
    bool updating_ = false;
};

static OtaUpdater otaUpdater;

#define ENABLE_WIFI_OTA

#endif
