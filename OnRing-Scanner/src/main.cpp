#include <Arduino.h>
#include <Sender.h>
#include <SparkFun_VL53L5CX_Library.h>
#include <Wire.h>

struct PololuPacket {
    // Data
};

Sender<PololuPacket> sender;
PololuPacket pololuData;

SparkFun_VL53L5CX pololu;
VL53L5CX_ResultsData rawPololuData;

uint8_t imageResolution = 0;
uint8_t imageWidth = 0;

void setup() {
    // Begin Statements
    sender.begin();
    Serial.begin(115200);
    Wire.begin(21, 20, 7);
    // Pololu SDA -> GPIO 21, SCL -> 20, LPn -> 7
    Wire.setClock(400000);

    if (pololu.begin() == false)
    {
      Serial.println(F("Error Initializing Pololu"));
      while (1);
    }

    pololu.setResolution(8*8);

    imageResolution = pololu.getResolution();
    imageWidth = sqrt(imageResolution);

    pololu.startRanging();
}

void loop() {
    if (pololu.isDataReady() == true) {
        if (pololu.getRangingData(&rawPololuData)) {
            for (int8_t y = 0; y <= imageWidth * (imageWidth - 1); y += imageWidth) {
                for (int8_t x = imageWidth - 1; x >= 0; x--) {
                    Serial.print("\t");
                    Serial.print(rawPololuData.distance_mm[x + y]);}
            }
            Serial.println();
        }
        Serial.println();
    }

    // Future place for raw data processing into pololuData

    sender.send(pololuData);
    delay(5);
}
