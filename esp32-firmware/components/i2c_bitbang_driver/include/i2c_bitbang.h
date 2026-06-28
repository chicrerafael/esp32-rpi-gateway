#ifndef I2C_BITBANG_H
#define I2C_BITBANG_H


enum i2c_bitbang_speed_mode {
    I2C_BITBANG_SPEED_STANDARD, // 100 kHz
    I2C_BITBANG_SPEED_FAST,     // 400 kHz
    I2C_BITBANG_SPEED_FAST_PLUS // 1 MHz
};

struct i2c_bitbang_driver_t {
    uint8_t sda_pin;
    uint8_t scl_pin;
    i2c_bitbang_speed_mode speed_mode;
    float delay_us[2];
};

void i2c_bitbang_init(struct i2c_bitbang_driver_t *driver);
static void i2c_bitbang_start(struct i2c_bitbang_driver_t *driver);
static void i2c_bitbang_stop(struct i2c_bitbang_driver_t *driver);

#endif //I2C_BITBANG_H