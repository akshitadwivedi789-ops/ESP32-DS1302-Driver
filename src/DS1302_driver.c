#include <stdint.h>
#include <DS1302_driver.h>
#include "esp_err.h"
#include "esp_rom_sys.h"


esp_err_t ds1302_init(void){
    GPIO_FUNC15_OUT_SEL_CFG_REG |= (1 << GPIO_FUNCx_OEN_SEL); //set CE as output
    GPIO_FUNC16_OUT_SEL_CFG_REG |= (1 << GPIO_FUNCx_OEN_SEL); // set sclk as output
    GPIO_FUNC17_OUT_SEL_CFG_REG |= (1 << GPIO_FUNCx_OEN_SEL); // Configure I/O as output initially


    GPIO_ENABLE_W1TS_REG = (1 << 15); // CE enable
    GPIO_ENABLE_W1TS_REG = (1 << 16); // SCLK enable
    GPIO_ENABLE_W1TS_REG = (1 << 17); // I/O enable

    GPIO_OUT_W1TC_REG = (1 << 15); // output LOW for CE
    GPIO_OUT_W1TC_REG = (1 << 16); // output LOW for SCLK
    GPIO_OUT_W1TC_REG = (1 << 17); // output LOW for I/O

    IO_MUX_GPIO17_REG |= (1 << 9); // enable input receiver

    return ESP_OK;


    //CE = output
    //SCLK = output
    //I/O = both directions // initially output

}




esp_err_t ds1302_clockPulse_read(void){

    GPIO_OUT_W1TS_REG = (1 << 16); // SCLK HIGH
    esp_rom_delay_us(1);
   
    GPIO_OUT_W1TC_REG = (1 << 16); // SCLK LOW
    esp_rom_delay_us(1);

    return ESP_OK;

}


esp_err_t ds1302_clockPulse_write(void){
    GPIO_OUT_W1TS_REG = (1 << 16); // SCLK HIGH
    esp_rom_delay_us(1);
    GPIO_OUT_W1TC_REG = (1 << 16); // SCLK LOW
    esp_rom_delay_us(1);

    return ESP_OK;


}


esp_err_t ds1302_io_drive(void){
    GPIO_ENABLE_W1TS_REG = (1 << 17); // Enable GPIO17 output driver
    return ESP_OK;
}

esp_err_t ds1302_io_release(void){
    GPIO_ENABLE_W1TC_REG = (1 << 17); // Disable GPIO17 output driver
    return ESP_OK;
}


uint8_t ds1302_read(void){
    return (GPIO_IN_REG >> 17) & 1; // Sample the I/O pin

}
 







uint8_t ds1302_readByte(void){
    uint8_t data = 0;

    for(int i = 0; i < 8; i++){
        
        uint8_t bit = ds1302_read();
        data |= (bit << i);
        ds1302_clockPulse_read();
 

    }
    return data;
}


esp_err_t ds1302_write(uint8_t data){
    ds1302_io_drive();
    for(int i = 0; i< 8; i++){
        if((data >> i) & 1){
            GPIO_OUT_W1TS_REG = (1 << 17); // Drive I/O HIGH
        }else{
            GPIO_OUT_W1TC_REG = (1 << 17); // Drive I/O LOW
        }
        
        ds1302_clockPulse_write();
    }

    return ESP_OK;
}

uint8_t ds1302_readReg(uint8_t address){
    GPIO_OUT_W1TS_REG = (1 << 15); // CE HIGH  
    esp_rom_delay_us(4);
    
    ds1302_write(address | 0x01); // Ensure LSB is 1 for read operation

    
    ds1302_io_release();
    
    uint8_t data = ds1302_readByte();
    

    GPIO_OUT_W1TC_REG = (1 << 15); // CE LOW 
    esp_rom_delay_us(2); 

    return data;
}


esp_err_t ds1302_writeReg(uint8_t address, uint8_t data){
    GPIO_OUT_W1TS_REG = (1 << 15); // CE HIGH  
    esp_rom_delay_us(4);

    ds1302_write(address & 0xFE); // Ensure LSB is 0 for write operation
    ds1302_write(data);           // Send the data byte

    GPIO_OUT_W1TC_REG = (1 << 15); // CE LOW  
    esp_rom_delay_us(2);

    return ESP_OK;

}





// I/O turnaround timing reference.
    //  // Release I/O
    // GPIO_ENABLE_W1TC_REG = (1 << 17);
    // // SCLK HIGH
    // GPIO_OUT_W1TS_REG = (1 << 16);
    // // Wait >= 1 us (tCH)
    // // SCLK LOW
    // GPIO_OUT_W1TC_REG = (1 << 16);
    // // Wait >= tCDD (800 ns)
    // // Read I/O
    // return (GPIO_IN_REG >> 17) & 1;


