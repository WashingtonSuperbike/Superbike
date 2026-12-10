#include "radio.h"
#include <Arduino.h>


void populateRadioPacket (struct RadioPacket *packet, superbike::Context *context) {
    findMinMax(
        context->battery_voltages.hv_cell_voltages, 
        CELL_COUNT, 
        &packet->max_cell_voltage, 
        &packet->min_cell_voltage
    );
    findMinMax(
        context->thermistor_temps.temps,
        THERMISTOR_COUNT,
        &packet->max_thermistor_temp,
        &packet->min_thermistor_temp
    );
    
    packet->motorStatsError = context->motor_stats.error_message; // 4 bytes 
    packet->throttle = context->motor_temps.throttle;
    packet->RPM = context->motor_stats.RPM; // 4 bytes
    packet->motor_controller_temperature = context->motor_temps.motor_controller_temperature; // 4 bytes
	packet->motor_controller_battery_voltage = context->motor_stats.motor_controller_battery_voltage; // 4 bytes
	packet->motor_current = context->motor_stats.motor_current; // 4 bytes
 	packet->hv_series_voltage = context->battery_voltages.hv_series_voltage; // 4 bytes
  	packet->aux_battery_voltage = context->battery_voltages.aux_battery_voltage; // 4 bytes
    packet->throttleTemp = context->motor_temps.throttle; //4 bytes
    packet->cellVoltageStatus = context->battery_voltages.cell_voltages_ready; // 1 byte

}

void findMinMax(float arr[], int n, float *max, float *min) {
    *max = arr[0];
    *min = arr[0];

    for (int i = 1; i < n; i++) {

        // Update max if arr[i] is larger
        if (arr[i] > *max)
            *max = arr[i];

        // Update min if arr[i] is smaller
        if (arr[i] < *min)
            *min = arr[i];
    }
}


