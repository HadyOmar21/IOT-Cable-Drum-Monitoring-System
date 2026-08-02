#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <avr/io.h>

#define F_CPU 16000000UL

#ifdef __cplusplus
extern "C" {

#endif


void UART_init(unsigned long baud);
void UART_transmit(char data);
void UART_printString(const char *str);
void UART_printNumber(int num);

#ifdef __cplusplus
}
#endif

#endif