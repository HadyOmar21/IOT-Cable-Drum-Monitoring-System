#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

#define MPU6050_ADDR 0x68

#define PWR_MGMT_1   0x6B
#define GYRO_ZOUT_H  0x47

typedef struct
{
    int16_t GyroZ;
} MPU6050_Data;

#ifdef __cplusplus
extern "C" {
#endif

void MPU6050_init(void);
void MPU6050_readGyroZ(MPU6050_Data *data);
void MPU6050_calibrateGyro(void);
float MPU6050_getAngle(float dt);

#ifdef __cplusplus
}
#endif

#endif