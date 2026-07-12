#include "i2c_bitbang.h"
#include "mpu6050.h"
#include "rom/ets_sys.h"



/* #######Start up procedure#######
    1- Reset geral - PWR_MGMT_1 (0x6B) bit7
    2- Wake up sensor - PWR_MGMT_1 (0x6B) bit6
    3- Select clock source - PWR_MGMT_1 (0x6B) bit 0 1 2
    4- Configure accel- 0x1C bit 3 e 4
        0 - 2g
        1 - 4g
        2 - 8g
        3 - 16g
    5- Config gyro - 0x1B bit 3 e 4
        0 - 250º/s
        1 - 500º/s
        2 - 1000º/s
        3 - 2000º/s
    6- Config digital filter - 0x1A
*/
i2c_bitbang_return_code mpu6050_init (i2c_bitbang_device_t *device){
    i2c_bitbang_return_code ret;
    ret = i2c_bitbang_write_reg(device,MPU6050_PWR_MGMT1,0x80);
    if(ret!= I2C_BITBANG_OK) return ret;
    ets_delay_us(100000);
    ret = i2c_bitbang_write_reg(device,MPU6050_PWR_MGMT1,0x01);
    if(ret!= I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_write_reg(device,MPU6050_ACCEL_CONFIG,0x08);
    if(ret!= I2C_BITBANG_OK) return ret;
    ret = i2c_bitbang_write_reg(device,MPU6050_GYRO_CONFIG,0x00);
    if(ret!= I2C_BITBANG_OK) return ret;
    return ret;
}

i2c_bitbang_return_code mpu6050_data_read(i2c_bitbang_device_t *device, mpu6050_raw_data_t *data){
    uint8_t addr = MPU6050_DATA_BEGIN;
    uint8_t MSB;
    uint8_t LSB;
    i2c_bitbang_return_code ret = I2C_BITBANG_OK;
    int i=0;
    while(addr<MPU6050_DATA_END){
        ret = i2c_bitbang_write_read(device,addr,&MSB);
        if(ret!= I2C_BITBANG_OK) return ret;
        ret = i2c_bitbang_write_read(device,addr+1,&LSB);
        if(ret!= I2C_BITBANG_OK) return ret;
        data->raw[i] = MSB <<8 | LSB;
        i++;
        addr +=2;
    }
    return ret;
}