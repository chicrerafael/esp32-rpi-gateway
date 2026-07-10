#ifndef I2C_BITBANG_H
#define I2C_BITBANG_H

#define bitbang_timeout 100
#define T_HIGH  1      
#define T_LOW   0     
#define T_SU_STA T_LOW  // setup time (repeated) start
#define T_HD_STA T_HIGH // hold time (repeated) start
#define T_SU_STP T_HIGH // setup time stop condition 
#define T_BUF T_LOW     // bus free time between stop and start
#define MPU6050_SENSOR_ADDR        0x68  // BME280 (ou 0x68 para MPU6050)
#define MPU6050_REG_CHIP_ID        0x75  // BME280 Chip ID (ou 0x75 para MPU6050 WHO_AM_I)
#define MPU6050_EXPECTED_CHIP_ID   0x98  // BME280 (ou 0x68 para MPU6050)

// Define I2C speed modes
typedef enum i2c_bitbang_speed_mode {
    I2C_BITBANG_SPEED_STANDARD, // 100 kHz
    I2C_BITBANG_SPEED_FAST,     // 400 kHz
    I2C_BITBANG_SPEED_FAST_PLUS // 1 MHz
}i2c_bitbang_speed_mode;

// Define return codes for operations
typedef enum i2c_bitbang_return_code {
    I2C_BITBANG_OK,
    I2C_BITBANG_ERROR,
    I2C_BITBANG_TIMEOUT
}i2c_bitbang_return_code;

// Define the I2C bit-banging driver structure
typedef struct i2c_bitbang_driver_t {
    uint8_t sda_pin;
    uint8_t scl_pin;
    i2c_bitbang_speed_mode speed_mode;
    float delay_us[2];
}i2c_bitbang_driver_t;

typedef struct i2c_bitbang_device_t{
    uint8_t address;
    i2c_bitbang_driver_t *driver;

}i2c_bitbang_device_t;

// Function prototypes for the I2C bit-banging driver

// Initialize the I2C bit-banging driver
void i2c_bitbang_init(i2c_bitbang_driver_t *driver);

// Test the I2C bit-banging driver by reading a byte from the specified register
int i2c_bitbang_test(i2c_bitbang_driver_t *driver,uint8_t *byte);

// Does a full I2C operation of writing the register to device + reading device answer
int i2c_bitbang_write_read(i2c_bitbang_device_t *device, uint8_t reg,uint8_t *buffer);

// Test if the read register value matches the expected MPU6050 chip ID
bool mpu6050_test_reg(uint8_t reg);


#endif //I2C_BITBANG_H