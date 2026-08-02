#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include <avr/io.h>
#include <util/delay.h>

#define F_SCL 100000UL  // 100kHz I2C
#define TWBR_VAL ((F_CPU/F_SCL)-16)/2

#ifdef __cplusplus
extern "C" {
#endif



void I2C_init(void);
void I2C_start(void);
void I2C_stop(void);
void I2C_write(uint8_t data);
uint8_t I2C_read_ack(void);
uint8_t I2C_read_nack(void);

#ifdef __cplusplus
}
#endif

#endif