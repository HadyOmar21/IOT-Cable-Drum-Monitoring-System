#ifndef LM35_H
#define LM35_H
#define F_CPU 16000000UL

#include <stdint.h>
#include <avr/io.h>
#include <util/delay.h>

#ifdef __cplusplus
extern "C" {
#endif
void ADC_init();
uint16_t ADC_read(uint8_t channel);
float LM35_getTemperature(uint8_t channel);
#ifdef __cplusplus
}
#endif

#endif