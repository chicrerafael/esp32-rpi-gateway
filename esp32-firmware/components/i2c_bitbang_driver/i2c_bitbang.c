#include <stdio.h>
#include "driver/gpio.h"
#include "rom/ets_sys.h"
#include "i2c_bitbang.h"

#define T_HIGH  1      
#define T_LOW   0     
#define T_SU_STA T_LOW  // setup time (repeated) start
#define T_HD_STA T_HIGH // hold time (repeated) start
#define T_SU_STP T_HIGH // setup time stop condition 
#define T_BUF T_LOW     // bus free time between stop and start

void i2c_bitbang_init(struct i2c_bitbang_driver_t *driver) {
   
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
            driver->delay_us[T_HIGH] = 4; //4us
            driver->delay_us[T_LOW] = 4.7;  //4us
            break;  
        case I2C_BITBANG_SPEED_FAST:
            driver->delay_us[T_HIGH] = 0.6; //0.6us
            driver->delay_us[T_LOW] = 1.3;  //1.3us
            break;
        case I2C_BITBANG_SPEED_FAST_PLUS:
            driver->delay_us[T_HIGH] = 0.26; //0.26us
            driver->delay_us[T_LOW] = 0.5;   //0.5us
            break;
    }
}

static void i2c_bitbang_start(struct i2c_bitbang_driver_t *driver) {
    gpio_set_level(driver->scl_pin,1);
    gpio_set_level(driver->sda_pin,1);
    ets_delay_us(driver->delay_us[T_SU_STA]);
    gpio_set_level(driver->sda_pin,0);
    ets_delay_us(driver->delay_us[T_HD_STA]);
    gpio_set_level(driver->scl_pin,0);
    ets_delay_us(driver->delay_us[T_LOW]);
}

static void i2c_bitbang_stop(struct i2c_bitbang_driver_t *driver) {
    gpio_set_level(driver->sda_pin,0);
    gpio_set_level(driver->scl_pin,1);
    ets_delay_us(driver->delay_us[T_SU_STP]);
    gpio_set_level(driver->sda_pin,1);
    ets_delay_us(driver->delay_us[T_BUF]);
}

void i2c_bitbang_write_bit(struct i2c_bitbang_driver_t *driver, uint8_t bit){
    gpio_set_level(driver->sda_pin,bit);
    gpio_set_level(driver->scl_pin,1);
    ets_delay_us(driver->delay_us[T_HIGH]);
    gpio_set_level(driver->scl_pin,0);
    ets_delay_us(driver->delay_us[T_LOW]);
}

bool i2c_bitbang_read_bit(struct i2c_bitbang_driver_t *driver){
    bool bit;
    gpio_set_level(driver->sda_pin,1);
    gpio_set_level(driver->scl_pin,1);
    ets_delay_us(driver->delay_us[T_HIGH]);
    bool = gpio_get_level(driver->sda_pin);
    gpio_set_level(driver->scl_pin,0);
    ets_delay_us(driver->delay_us(T_LOW));
    return bool;
}


void i2c_bitbang_write_byte(struc i2c_bitbang_driver_t *driver, uint8_t byte){
    for (size_t i = 0; i < 8; i++)
    {
        i2c_bitbang_write_bit(driver,byte[i]);
    }
    
    return !i2c_bitbang_read_bit(driver)
}