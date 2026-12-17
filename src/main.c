/*
 * DS1302 Driver Demonstration
 *
 * Initialises the RTC communication interface, reads the
 * seconds, minutes and hours registers, converts BCD values
 * into decimal values and displays the current time through
 * the serial monitor approximately once per second.
 *
 * Assumes an enabled RTC oscillator and 24-hour mode.
 */

#include <DS1302_driver.h>
#include <stdint.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"




uint8_t bcd_to_dec(uint8_t bcd) {
    return ((bcd >> 4) & 0x0F) * 10 + (bcd & 0x0F);
}



void app_main() {
    vTaskDelay(pdMS_TO_TICKS(2000));
    printf("Init of DS1302...\n");
    if(ds1302_init() != ESP_OK){
        printf("DS1302 initialisation failed.\n");
        return;
    }
    printf("DS1302 initialisation successful.\n");
    ds1302_writeReg(0x8E, 0x00); // write protection turned off
    esp_rom_delay_us(10);

    // Optional RTC configuration:
    // ds1302_writeReg(0x80, 0x00); // Enable oscillator and set seconds to 0
    // ds1302_writeReg(0x82, 0x19); // Set minutes to 19
    // ds1302_writeReg(0x84, 0x06); // Set hours to 6 (24-hour mode)

    ds1302_writeReg(0x8E, 0x80); // write protection turned on 


    while(1){
        uint8_t raw_seconds = ds1302_readReg(0x81);
        uint8_t raw_minutes = ds1302_readReg(0x83);
        uint8_t raw_hours = ds1302_readReg(0x85);

        // printf("Raw Reg 0x81: 0x%2X\n", raw_seconds);
        // printf("Raw Reg 0x83: 0x%2X\n", raw_minutes);
        // printf("Raw Reg 0x85: 0x%2X\n", raw_hours);
        // vTaskDelay(pdMS_TO_TICKS(1000));

        int seconds = bcd_to_dec(raw_seconds & 0x7F); // Mask CH bit
        int minutes = bcd_to_dec(raw_minutes);
        int hours   = bcd_to_dec(raw_hours & 0x3F);   // Mask 12/24 bit

        printf("Current Time: %02d:%02d:%02d\n", hours, minutes, seconds);
        vTaskDelay(pdMS_TO_TICKS(1000));

    }
}


