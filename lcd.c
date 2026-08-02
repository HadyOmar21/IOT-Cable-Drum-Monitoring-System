#include "lcd.h"

static void LCD_pulse(uint8_t data) {
    I2C_start();
    I2C_write(LCD_ADDR << 1);
    I2C_write(data | 0x04);
    I2C_stop();
    _delay_us(1);
    I2C_start();
    I2C_write(LCD_ADDR << 1);
    I2C_write(data & ~0x04);
    I2C_stop();
    _delay_us(50);
}
static void LCD_send4(uint8_t nibble) {
    LCD_pulse(nibble | 0x08);
}

static void LCD_command(uint8_t cmd) {
    uint8_t high = cmd & 0xF0;
    uint8_t low = (cmd << 4) & 0xF0;
    LCD_send4(high);
    LCD_send4(low);
}


static void LCD_data(uint8_t data) {
    uint8_t high = data & 0xF0;
    uint8_t low = (data << 4) & 0xF0;
    LCD_send4(high | 0x01);
    LCD_send4(low  | 0x01);
}

// Public functions
void LCD_init() {
    _delay_ms(50);
    LCD_send4(0x30);
    _delay_ms(5);
    LCD_send4(0x30);
    _delay_us(100);
    LCD_send4(0x30);
    LCD_send4(0x20);
    LCD_command(0x28); // 4-bit mode, 2 lines
    LCD_command(0x0C); // Display ON, cursor OFF
    LCD_command(0x06); // Entry mode
    LCD_command(0x01); // Clear display
    _delay_ms(2);
}

void LCD_setCursor(uint8_t col, uint8_t row) {
    uint8_t row_offsets[2] = {0x00, 0x40};
    LCD_command(0x80 | (col + row_offsets[row]));
}

void LCD_print(const char* str) {
    while (*str) LCD_data(*str++);
}