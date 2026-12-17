#pragma once 
#include <stdint.h>
#include "esp_err.h"




#define GPIO_BASE 0x60004000 
#define IO_MUX_BASE 0x60009000

#define GPIO_FUNC15_OUT_SEL_CFG_REG (*(volatile uint32_t *)(GPIO_BASE + 0x0590)) // CE
#define GPIO_FUNC16_OUT_SEL_CFG_REG (*(volatile uint32_t *)(GPIO_BASE + 0x0594)) // SCLK
#define GPIO_FUNC17_OUT_SEL_CFG_REG (*(volatile uint32_t *)(GPIO_BASE + 0x0598)) // I/O
#define GPIO_ENABLE_W1TS_REG (*(volatile uint32_t *)(GPIO_BASE + 0x0024))
#define GPIO_ENABLE_W1TC_REG (*(volatile uint32_t *)(GPIO_BASE + 0x0028))
#define GPIO_OUT_W1TC_REG (*(volatile uint32_t *)(GPIO_BASE + 0x000C))
#define GPIO_OUT_W1TS_REG (*(volatile uint32_t *)(GPIO_BASE + 0x0008))
#define GPIO_IN_REG (*(volatile uint32_t *)(GPIO_BASE + 0x003C))
#define IO_MUX_GPIO17_REG (*(volatile uint32_t *)(IO_MUX_BASE + 0x0048))


// (0x0004+4*17)




#define GPIO_FUNCx_OEN_SEL 10



// Low-level communication functions
uint8_t ds1302_read(void);

esp_err_t ds1302_io_drive(void);

esp_err_t ds1302_io_release(void);

esp_err_t ds1302_clockPulse_read(void);
esp_err_t ds1302_clockPulse_write(void);


// Driver interface functions
esp_err_t ds1302_init(void);
uint8_t ds1302_readByte(void);
esp_err_t ds1302_write(uint8_t address);
uint8_t ds1302_readReg(uint8_t address);
esp_err_t ds1302_writeReg(uint8_t address, uint8_t data);



