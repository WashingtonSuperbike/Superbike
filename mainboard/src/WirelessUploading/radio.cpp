#include "radio.h"
HardwareSerial HC12(1);
void radioData() {
    static float rpm           = 0.0f;
    static float bms_voltage   = 0.0f;
    static float motor_current = 0.0f;
    static float battery_temp  = 0.0f;
    static float MCU_voltage   = 0.0f;
    static float motor_temp    = 0.0f;
    static float MCU_temp      = 0.0f;
    static int   error         = 0;
 
    rpm           = 500.0f + (rand() % 4500);
    bms_voltage   = 42.0f  + (rand() % 100)  / 10.0f;
    motor_current = 0.0f   + (rand() % 2000) / 10.0f;
    battery_temp  = 20.0f  + (rand() % 450)  / 10.0f;
    MCU_voltage   = 3.0f   + (rand() % 20)   / 10.0f;
    motor_temp    = 25.0f  + (rand() % 750)  / 10.0f;
    MCU_temp      = 25.0f  + (rand() % 550)  / 10.0f;
    error         = rand() % 2;

    RadioData data;
    data.rpm           = &rpm;
    data.bms_voltage   = &bms_voltage;
    data.motor_current = &motor_current;
    data.battery_temp  = &battery_temp;
    data.MCU_voltage   = &MCU_voltage;
    data.motor_temp    = &motor_temp;
    data.MCU_temp      = &MCU_temp;
    data.error         = &error;
 
    sendRadioData(data);
}
 
void sendRadioData(RadioData data) {
    RadioPacket packet;
    packet.rpm           = *data.rpm;
    packet.bms_voltage   = *data.bms_voltage;
    packet.motor_current = *data.motor_current;
    packet.battery_temp  = *data.battery_temp;
    packet.MCU_voltage   = *data.MCU_voltage;
    packet.motor_temp    = *data.motor_temp;
    packet.MCU_temp      = *data.MCU_temp;
    packet.error         = *data.error;
 
    uint8_t* bytes = (uint8_t*)&packet;
    uint8_t checksum = 0;
    for (size_t i = 0; i < sizeof(RadioPacket); i++) {
        checksum += bytes[i];
    }
 
    HC12.write(START_BYTE);
    HC12.write(bytes, sizeof(RadioPacket));
    HC12.write(checksum);
    HC12.write(END_BYTE);
}
 
void receiveRadioData() {
    if (HC12.available() < 1 + (int)sizeof(RadioPacket) + 1 + 1) return;
 
    if (HC12.peek() != START_BYTE) {
        HC12.read();
        return;
    }
    HC12.read(); // consume START_BYTE
 
    RadioPacket incoming;
    uint8_t* bytes = (uint8_t*)&incoming;
    for (size_t i = 0; i < sizeof(RadioPacket); i++) {
        bytes[i] = HC12.read();
    }
 
    uint8_t received_checksum = HC12.read();
    uint8_t computed_checksum = 0;
    for (size_t i = 0; i < sizeof(RadioPacket); i++) {
        computed_checksum += bytes[i];
    }
 
    if (HC12.read() != END_BYTE)              return;
    if (received_checksum != computed_checksum) return;
 
    Serial.print("RPM: ");           Serial.println(incoming.rpm);
    Serial.print("BMS Voltage: ");   Serial.println(incoming.bms_voltage);
    Serial.print("Motor Current: "); Serial.println(incoming.motor_current);
    Serial.print("Battery Temp: ");  Serial.println(incoming.battery_temp);
    Serial.print("MCU Voltage: ");   Serial.println(incoming.MCU_voltage);
    Serial.print("Motor Temp: ");    Serial.println(incoming.motor_temp);
    Serial.print("MCU Temp: ");      Serial.println(incoming.MCU_temp);
    Serial.print("Error: ");         Serial.println(incoming.error);
}

void checkHC12Config() {
    digitalWrite(HC12_SET_PIN, LOW);    // command mode
    delay(100);
    while (HC12.available()) HC12.read();   // clear old bytes
    HC12.print("AT+RX");
    delay(300);
    Serial.println("--- HC-12 config ---");
    while (HC12.available()) Serial.write(HC12.read());
    Serial.println("--- end ---");
    digitalWrite(HC12_SET_PIN, HIGH);   // back to normal
    delay(100);
}