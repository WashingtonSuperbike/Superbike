#include <Arduino.h>
#include "send.h"
#include <RadioLib.h>

//Set pins correctly once we get the board
constexpr uint8_t NSS_PIN = 10;
constexpr uint8_t DIO1_PIN = 2;
constexpr uint8_t NRST_PIN = 9;
constexpr uint8_t BUSY_PIN = 3;

SX1262 radio = new Module(NSS_PIN, DIO1_PIN, NRST_PIN, BUSY_PIN);

