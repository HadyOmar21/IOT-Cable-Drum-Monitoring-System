#include "mpu6050.h"
#include "i2c.h"
#include <util/delay.h>

//  STATE VARIABLES 
static float angle = 0.0f;
static float gyro_offset = 0.0f;

// Kalman filter variables
static float kalman_angle = 0.0f;
static float kalman_bias = 0.0f;
static float P[2][2] = {{1, 0}, {0, 1}};

//  I2C HELPERS 
static void MPU_write(uint8_t reg, uint8_t data){
    I2C_start();
    I2C_write(MPU6050_ADDR << 1);
    I2C_write(reg);
    I2C_write(data);
    I2C_stop();
}

static void MPU_read(uint8_t reg, uint8_t* buffer, uint8_t len){
    I2C_start();
    I2C_write(MPU6050_ADDR << 1);
    I2C_write(reg);

    I2C_start();
    I2C_write((MPU6050_ADDR << 1) | 1);

    for(uint8_t i = 0; i < len - 1; i++) {
        buffer[i] = I2C_read_ack();
    }
    buffer[len - 1] = I2C_read_nack();

    I2C_stop();
}

//  INIT 
void MPU6050_init(void){
    I2C_init();
    MPU_write(PWR_MGMT_1, 0x00);
    _delay_ms(100);
}

//  READ GYRO 
void MPU6050_readGyroZ(MPU6050_Data *data){
    uint8_t buffer[2];
    MPU_read(GYRO_ZOUT_H, buffer, 2);
    data->GyroZ = (int16_t)((buffer[0] << 8) | buffer[1]);
}

//  CALIBRATION 
void MPU6050_calibrateGyro(void){
    MPU6050_Data data;
    float sum = 0.0f;
    const int samples = 200;

    for(int i = 0; i < samples; i++){
        MPU6050_readGyroZ(&data);
        sum += data.GyroZ;
        _delay_ms(5);
    }

    gyro_offset = sum / samples;
}

//  KALMAN FILTER 
static float kalmanUpdate(float newAngle, float newRate, float dt)
{
    float Q_angle = 0.001f;
    float Q_bias = 0.003f;
    float R_measure = 0.03f;

    //Prediction
    float rate = newRate - kalman_bias;
    kalman_angle += dt * rate;

    // Error covariance prediction
    P[0][0] += dt * (dt * P[1][1] - P[0][1] - P[1][0] + Q_angle);
    P[0][1] -= dt * P[1][1];
    P[1][0] -= dt * P[1][1];
    P[1][1] += Q_bias * dt;

    //  Update 
    float S  = P[0][0] + R_measure;
    float K0 = P[0][0] / S;
    float K1 = P[1][0] / S;

    float y = newAngle - kalman_angle;

    kalman_angle += K0 * y;
    kalman_bias  += K1 * y;

    P[0][0] -= K0 * P[0][0];
    P[0][1] -= K0 * P[0][1];
    P[1][0] -= K1 * P[0][0];
    P[1][1] -= K1 * P[0][1];

    return kalman_angle;
}

//  ANGLE FUNCTION
float MPU6050_getAngle(float dt){
    MPU6050_Data data;

    MPU6050_readGyroZ(&data);

    // Remove offset
    float gyroZ = data.GyroZ - gyro_offset;

    // Convert to rad/s
    float gyroZ_rad = (gyroZ / 131.0f) * (3.14159265f / 180.0f);

    // Raw integration
    angle += gyroZ_rad * dt;

    if (angle < 0.0f) {
        angle = 0.0f;
    }

    // Apply Kalman filter
    return kalmanUpdate(angle, gyroZ_rad, dt);
}