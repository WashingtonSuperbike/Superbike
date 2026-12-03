
// Include header files
#include <Arduino.h>
#include "WirelessUploading/radio.h"
#include "WirelessUploading/ota.h"
 
#define TRANSMIT_INTERVAL_MS 200
 
void setup() {
    pinMode(HC12_SET_PIN, OUTPUT);
    digitalWrite(HC12_SET_PIN, HIGH);
    Serial.begin(115200);
    delay(2000);
    Serial.println("Here");
 
    HC12.begin(HC12_BAUD, SERIAL_8N1, HC12_RX_PIN, HC12_TX_PIN);
    // checkHC12Config();
    srand(millis());
    otaBegin();
    Serial.println(IS_TRANSMITTER ? "[TX] Transmitter ready" : "[RX] Receiver ready");
}
 
void loop() {
    otaLoop();
 
    if (IS_TRANSMITTER) {
        static unsigned long lastSend = 0;
        if (millis() - lastSend >= TRANSMIT_INTERVAL_MS) {
            lastSend = millis();
            Serial.println("sent");
            radioData();
        }
    } else {
        receiveRadioData();
    }
}
