#include <stdint.h>
// ########## Device's addresses & registers ##########
#define MPU6050_SENSOR_ADDR        0x68  // BME280 (ou 0x68 para MPU6050)
#define MPU6050_REG_CHIP_ID        0x75  // BME280 Chip ID (ou 0x75 para MPU6050 WHO_AM_I)
#define MPU6050_EXPECTED_CHIP_ID   0x98  // BME280 (ou 0x68 para MPU6050)
#define MPU6050_PWR_MGMT1          0X6B 
#define MPU6050_ACCEL_CONFIG       0X1C
#define MPU6050_GYRO_CONFIG        0X1B
#define MPU6050_DATA_BEGIN         0x3B
#define MPU6050_DATA_END           0x48

typedef union {
    struct __attribute__ ((packed)){
        int16_t accel_x;
        int16_t accel_y;
        int16_t accel_z;
        int16_t temp;
        int16_t gyro_x;
        int16_t gyro_y;
        int16_t gyro_z;
    };
    int16_t raw[7];
}mpu6050_raw_data_t;


