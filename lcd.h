#ifndef LCD_H
#define LCD_H

#include <stdint.h>
#include "i2c.h"
#include <util/delay.h>

#define LCD_ADDR 0x27

#ifdef __cplusplus
extern "C" {
#endif

void LCD_init();
void LCD_setCursor(uint8_t col, uint8_t row);
void LCD_print(const char* str);

#ifdef __cplusplus
}
#endif

#endif