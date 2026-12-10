#include <Arduino.h>
#include <Sender.h>
#include <SparkFun_VL53L5CX_Library.h>
#include <Wire.h>

// This is my file for teh 2026-2027 Destination Imagination Get Sorted challenge
// This package is meant to be installed onto the board mounted to the scanning ring

struct PololuPacket {
    int16_t distances[64];
} __attribute__((packed));

Sender<PololuPacket> sender;
PololuPacket pololuData;

SparkFun_VL53L5CX pololu;
VL53L5CX_ResultsData rawPololuData;

uint8_t imageResolution = 0;
uint8_t imageWidth = 0;

const uint8_t LPnPin = 7;
const uint8_t interruptPin = 5;

volatile bool pololuReady = false;

void IRAM_ATTR makePololuReady() {
    pololuReady = true;
}

void setup() {
    // Begin Statements
    pinMode(LPnPin, OUTPUT);
    pinMode(interruptPin, INPUT);
    pinMode(8, OUTPUT);

    digitalWrite(LPnPin, HIGH);

    Wire.begin(21, 20);
    // Pololu SDA -> GPIO 21, SCL -> 20, LPn -> 7, INT -> 5
    Wire.setClock(400000);

    if (pololu.begin() == false) {
      Serial.println(F("Error Initializing Pololu"));
      while (1);
    }

    pololu.setResolution(8*8);
    pololu.setRangingFrequency(15);
    pololu.setIntegrationTime(16);

    imageResolution = pololu.getResolution();
    imageWidth = sqrt(imageResolution);

    attachInterrupt(digitalPinToInterrupt(interruptPin), makePololuReady, FALLING);
    pololuReady = false;
    pololu.startRanging();

    sender.begin();
    Serial.begin(115200);
}

void loop() {

    if (pololuReady == true) {
        pololuReady = false;
        if (pololu.getRangingData(&rawPololuData)) {
            for (int8_t y = 0; y <= imageWidth * (imageWidth - 1); y += imageWidth) {
                for (int8_t x = imageWidth - 1; x >= 0; x--) {
                    if (rawPololuData.nb_target_detected[x + y]) {
                        if (rawPololuData.target_status[x + y] == 5 || rawPololuData.target_status[x + y] == 9) {
                            digitalWrite(8, LOW);
                            Serial.print("\t");
                            Serial.print(rawPololuData.distance_mm[x + y]);
                            pololuData.distances[x + y] = rawPololuData.distance_mm[x + y];
                        } else {
                            pololuData.distances[x + y] = -1;
                        }
                    } else {
                        pololuData.distances[x + y] = -1;
                    }
                }
            }
            sender.send(pololuData);
            Serial.println();
        }
    } else {
        digitalWrite(8, HIGH);
    }
}
