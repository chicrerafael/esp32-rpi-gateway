#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "driver/gpio.h"
#include "rom/ets_sys.h"
#include <stdbool.h>
#include <stdint.h>
#include "i2c_bitbang.h"

#define SDA_PIN 18
#define SCL_PIN 19
#define I2C_MODE I2C_BITBANG_SPEED_FAST

i2c_bitbang_driver_t driver;
i2c_bitbang_device_t MPU6050;
i2c_bitbang_device_t BME280;

void app_main(void){
    
    i2c_bitbang_driver_t driver = {
        .sda_pin = SDA_PIN,
        .scl_pin = SCL_PIN,
        .speed_mode = I2C_MODE
    };

    i2c_bitbang_device_t MPU6050 = {
        .address = MPU6050_SENSOR_ADDR,
        .driver = &driver
    };

    i2c_bitbang_device_t BME280 = {
        .address = BME280_SENSOR_ADDR,
        .driver = &driver
    };

    while (1)
    {
        uint8_t reg =0;
        i2c_bitbang_init(&driver);
        i2c_bitbang_test(&driver,&reg);

        if(mpu6050_test_reg(reg)){
            printf("Registrador correto encontrado: %x \n",reg);
        }else{
            printf("Registrador errado encontrado: %x \n",reg);
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
        
    }
}