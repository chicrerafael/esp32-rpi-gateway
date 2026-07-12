#include <stdio.h>
#include "driver/gpio.h"
#include "rom/ets_sys.h"
#include <stdbool.h>
#include <stdint.h>
#include "esp_timer.h"
#include "i2c_bitbang.h"



void i2c_bitbang_init(i2c_bitbang_driver_t *driver) {
   
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << driver->sda_pin) | (1ULL << driver->scl_pin),
        .mode = GPIO_MODE_INPUT_OUTPUT_OD,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    switch (driver->speed_mode) {
        case I2C_BITBANG_SPEED_STANDARD:
            driver->delay_us[T_HIGH] = 5; //5us
            driver->delay_us[T_LOW] = 5;  //5us
            break;  
        case I2C_BITBANG_SPEED_FAST:
            driver->delay_us[T_HIGH] = 1; //0.6us
            driver->delay_us[T_LOW] = 1;  //1.3us
            break;
       /*   ##### a função ets_delay_us não consegue lidar com valores menores que 1us, então outra maneira será  necessária
                para implementar a velocidade Fast Plus (1 MHz) #####*/
            case I2C_BITBANG_SPEED_FAST_PLUS:
            driver->delay_us[T_HIGH] = 0.26; //0.26us
            driver->delay_us[T_LOW] = 0.5;   //0.5us
            break;
    }
}

static int i2c_bitbang_start(i2c_bitbang_driver_t *driver) {
    int64_t timer_init = 0;
    int64_t timer_actual = 0;    
    gpio_set_level(driver->scl_pin,1);
    gpio_set_level(driver->sda_pin,1);
    timer_init = esp_timer_get_time();
    while((gpio_get_level(driver->scl_pin) ==0) || (gpio_get_level(driver->sda_pin) ==0)){// check for system failure or bus busy
        timer_actual = esp_timer_get_time();
        if((timer_actual - timer_init) > bitbang_timeout){
            return I2C_BITBANG_ERROR;
        }
    }
    ets_delay_us(driver->delay_us[T_SU_STA]);
    gpio_set_level(driver->sda_pin,0);
    ets_delay_us(driver->delay_us[T_HD_STA]);
    gpio_set_level(driver->scl_pin,0);
    ets_delay_us(driver->delay_us[T_LOW]);
    return I2C_BITBANG_OK;
}

static int i2c_bitbang_stop(i2c_bitbang_driver_t *driver) {
    int64_t timer_init = 0;
    int64_t timer_actual = 0;
    gpio_set_level(driver->sda_pin,0);
    gpio_set_level(driver->scl_pin,1);
    timer_init = esp_timer_get_time();
    while((gpio_get_level(driver->scl_pin) ==0) || (gpio_get_level(driver->sda_pin) ==0)){// check for system failure or bus busy
        timer_actual = esp_timer_get_time();
        if((timer_actual - timer_init) > bitbang_timeout){
            return I2C_BITBANG_ERROR;
        }
    }
    ets_delay_us(driver->delay_us[T_SU_STP]);
    gpio_set_level(driver->sda_pin,1);
    ets_delay_us(driver->delay_us[T_BUF]);
    return I2C_BITBANG_OK;
}

static int i2c_bitbang_write_bit(i2c_bitbang_driver_t *driver, uint8_t bit){
    int64_t timer_init = 0;
    int64_t timer_actual = 0;
    gpio_set_level(driver->sda_pin,bit);
    gpio_set_level(driver->scl_pin,1);
    timer_init = esp_timer_get_time();
    while(gpio_get_level(driver->scl_pin) ==0){// wait for clock stretching
        timer_actual = esp_timer_get_time();
        if((timer_actual - timer_init) > bitbang_timeout){
            return I2C_BITBANG_TIMEOUT;
        }
    }
    ets_delay_us(driver->delay_us[T_HIGH]);
    gpio_set_level(driver->scl_pin,0);
    ets_delay_us(driver->delay_us[T_LOW]);
    return I2C_BITBANG_OK;
}

static int i2c_bitbang_read_bit(i2c_bitbang_driver_t *driver, uint8_t *bit){
    int64_t timer_init;
    int64_t timer_actual = 0;
    gpio_set_level(driver->sda_pin,1);
    gpio_set_level(driver->scl_pin,1);
    timer_init = esp_timer_get_time();
    while(gpio_get_level(driver->scl_pin) ==0){// wait for clock stretching
        timer_actual = esp_timer_get_time();
        if((timer_actual - timer_init) > bitbang_timeout){
            return I2C_BITBANG_TIMEOUT;
        }
    }
    ets_delay_us(driver->delay_us[T_HIGH]);
    *bit = gpio_get_level(driver->sda_pin);
    gpio_set_level(driver->scl_pin,0);
    ets_delay_us(driver->delay_us[T_LOW]);
    return I2C_BITBANG_OK;
}


static int i2c_bitbang_write_byte(i2c_bitbang_driver_t *driver, uint8_t byte){
    uint8_t mask = 1<<7;    
    uint8_t ack = 0;
    for (size_t i = 0; i < 8; i++)
    {
        if(i2c_bitbang_write_bit(driver,byte & mask) == I2C_BITBANG_TIMEOUT){
            i2c_bitbang_stop(driver);
            return I2C_BITBANG_TIMEOUT;
        }
        mask >>=1;
    }
    
    if(i2c_bitbang_read_bit(driver, &ack) == I2C_BITBANG_TIMEOUT){
        i2c_bitbang_stop(driver);
        return I2C_BITBANG_TIMEOUT;
    }

    if(ack != 0) {
        i2c_bitbang_stop(driver);
        return I2C_BITBANG_ERROR; 
    }

    return I2C_BITBANG_OK;
}

// Function to read a byte from de I2C bus. Doesn't return ACK/NACK, the caller must handle it.
static int i2c_bitbang_read_byte(i2c_bitbang_driver_t *driver, uint8_t *byte){
    *byte = 0;
    uint8_t bit =0;
    for (size_t i = 0; i < 8; i++)
     {
        *byte <<=1;
        if(i2c_bitbang_read_bit(driver, &bit) == I2C_BITBANG_TIMEOUT){
            i2c_bitbang_stop(driver);
            return I2C_BITBANG_TIMEOUT;
        }
        *byte |= bit;
     }
     return I2C_BITBANG_OK;
     
}

/* Function to test the full I2C driver with a MPU 6050 sensor
   It reads the WHO_AM_I register and returns the value read.
   The caller must check if the value is correct.
*/
int i2c_bitbang_test(i2c_bitbang_driver_t *driver,uint8_t *byte){
    int ret = I2C_BITBANG_OK;
    i2c_bitbang_start(driver);
    ret=i2c_bitbang_write_byte(driver,MPU6050_SENSOR_ADDR<<1|0);
    if(ret != I2C_BITBANG_OK) return ret;
    ret=i2c_bitbang_write_byte(driver,MPU6050_REG_CHIP_ID);
    if(ret != I2C_BITBANG_OK) return ret;
    ret=i2c_bitbang_start(driver);
    if(ret != I2C_BITBANG_OK) return ret;
    ret=i2c_bitbang_write_byte(driver,MPU6050_SENSOR_ADDR<<1|1);
    if(ret != I2C_BITBANG_OK) return ret;
    ret=i2c_bitbang_read_byte(driver, byte);
    if(ret != I2C_BITBANG_OK) return ret;
    ret=i2c_bitbang_stop(driver);
    if(ret != I2C_BITBANG_OK) return ret;
    return ret;
}

int i2c_bitbang_write_read(i2c_bitbang_device_t *device, uint8_t reg,uint8_t *buffer){
    int ret = I2C_BITBANG_OK;
    ret = i2c_bitbang_start(device->driver);
    if(ret!= I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_write_byte(device->driver,device->address<<1|0);
    if(ret!= I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_write_byte(device->driver,reg);
    if(ret != I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_start(device->driver);
    if(ret!= I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_write_byte(device->driver,device->address<<1|1);
    if(ret != I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_read_byte(device->driver,buffer);
    if(ret != I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_stop(device->driver);
    if(ret!= I2C_BITBANG_OK) return ret;

    return ret;
}

int i2c_bitbang_write_reg(i2c_bitbang_device_t *device, uint8_t reg, uint8_t data){
    int ret = I2C_BITBANG_OK;
    ret = i2c_bitbang_start(device->driver);
    if(ret!= I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_write_byte(device->driver,device->address<<1|0);
    if(ret!= I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_write_byte(device->driver,reg);
    if(ret != I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_write_byte(device->driver, data);
    if(ret != I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_stop(device->driver);
    if(ret!= I2C_BITBANG_OK) return ret;
    return ret;
}

// Function to test if the read register value matches the expected MPU6050 chip ID
bool mpu6050_test_reg(uint8_t reg){
    return (reg==MPU6050_EXPECTED_CHIP_ID? 1 : 0);
}