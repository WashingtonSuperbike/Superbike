#pragma once
#include <Arduino.h>

#define IS_TRANSMITTER false
#define HC12_RX_PIN 9
#define HC12_TX_PIN 8
#define HC12_SET_PIN 3
#define HC12_BAUD   9600

#define START_BYTE 0xAA
#define END_BYTE   0x55

typedef struct {
    float* rpm;
    float* bms_voltage;
    float* motor_current;
    float* battery_temp;
    float* MCU_voltage;
    float* motor_temp;
    float* MCU_temp;
    int*   error;
} RadioData;

typedef struct {
    float rpm;
    float bms_voltage;
    float motor_current;
    float battery_temp;
    float MCU_voltage;
    float motor_temp;
    float MCU_temp;
    int   error;
} RadioPacket;

// Defined in radio.cpp. "extern" lets main.cpp use it too.
extern HardwareSerial HC12;

void radioData();
void sendRadioData(RadioData data);
void receiveRadioData();
void checkHC12Config();