#ifndef I2C_BITBANG_H
#define I2C_BITBANG_H

#define bitbang_timeout 100
#define T_HIGH  1      
#define T_LOW   0     
#define T_SU_STA T_LOW  // setup time (repeated) start
#define T_HD_STA T_HIGH // hold time (repeated) start
#define T_SU_STP T_HIGH // setup time stop condition 
#define T_BUF T_LOW     // bus free time between stop and start
#define SENSOR_ADDR        0x68  // BME280 (ou 0x68 para MPU6050)
#define REG_CHIP_ID        0x75  // BME280 Chip ID (ou 0x75 para MPU6050 WHO_AM_I)
#define EXPECTED_CHIP_ID   0x98  // BME280 (ou 0x68 para MPU6050)

enum i2c_bitbang_speed_mode {
    I2C_BITBANG_SPEED_STANDARD, // 100 kHz
    I2C_BITBANG_SPEED_FAST,     // 400 kHz
    I2C_BITBANG_SPEED_FAST_PLUS // 1 MHz
};

enum i2c_bitbang_return_code {
    I2C_BITBANG_OK,
    I2C_BITBANG_ERROR,
    I2C_BITBANG_TIMEOUT
};

struct i2c_bitbang_driver_t {
    uint8_t sda_pin;
    uint8_t scl_pin;
    enum i2c_bitbang_speed_mode speed_mode;
    float delay_us[2];
};

void i2c_bitbang_init(struct i2c_bitbang_driver_t *driver);
int i2c_bitbang_test(struct i2c_bitbang_driver_t *driver,uint8_t *byte);
bool mpu6050_test_reg(uint8_t reg);


#endif //I2C_BITBANG_H