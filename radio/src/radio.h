#pragma once
#include "Context.h"

struct RadioPacket {
    float max_cell_voltage; // 4 bytes
    float min_cell_voltage;
    float max_thermistor_temp; // 4 bytes
    float min_thermistor_temp; // 4 bytes

    int motorStatsError; // 4 bytes
    float throttle;
    float RPM; // 4 bytes
	float motor_controller_temperature; // 4 bytes
	float motor_controller_battery_voltage; // 4 bytes
	float motor_current; // 4 bytes
 	float hv_series_voltage; // 4 bytes
  	float aux_battery_voltage; // 4 bytes
    float motorTemp;
    float throttleTemp; //4 bytes
// BMS Status
    uint8_t bms_status_flag; //8 bits
    uint8_t bms_c_id; //8 bits
    uint8_t bms_c_fault;  //8 bits
    uint8_t ltc_fault;  //8 bits
    bool cellVoltageStatus; // 1 byte
};

void populateRadioPacket (struct RadioPacket *packet, Context *context);

void findMinMax(float arr[], int n, float *max, float *min);

