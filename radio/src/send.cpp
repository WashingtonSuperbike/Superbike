#include <Arduino.h>
#include "send.h"
#include <RadioLib.h>

//Set pins correctly once we get the board
constexpr uint8_t NSS_PIN = 10;
constexpr uint8_t DIO1_PIN = 2;
constexpr uint8_t NRST_PIN = 9;
constexpr uint8_t BUSY_PIN = 3;

//radio frequency
constexpr uint32_t RADIO_FREQ_MHZ = 434;

SX1262 radio = new Module(NSS_PIN, DIO1_PIN, NRST_PIN, BUSY_PIN);

//Code to initialize the radio module
//Returns 0 if successful, non-zero otherwise
int radioInit(){
    radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V6;
    Serial.print(F("[SX1262] Initializing ... "));
    ConfigLoRa_t config;
    config.frequency = RADIOLIB_UNIT_MEGA(RADIO_FREQ_MHZ);
    
    int state = radio.begin(config);
    if (state == RADIOLIB_ERR_NONE) {
        Serial.println(F("success!"));
    } else {
        Serial.print(F("failed, code "));
        Serial.println(state);
    }
    return state;
}