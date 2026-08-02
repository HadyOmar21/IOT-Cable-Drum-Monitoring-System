#include "uart.h"


void UART_init(unsigned long baud)
{
    unsigned int ubrr = F_CPU/16/baud - 1;

    // Set baud rate
    UBRR0H = (unsigned char)(ubrr >> 8);
    UBRR0L = (unsigned char)ubrr;

    // Enable transmitter
    UCSR0B = (1 << TXEN0);

    // Set frame format: 8 data, 1 stop bit
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_transmit(char data)
{
    while (!(UCSR0A & (1 << UDRE0))); // Wait buffer empty
    UDR0 = data;
}

void UART_printString(const char *str)
{
    while (*str)
    {
        UART_transmit(*str++);
    }
}

void UART_printNumber(int num)
{
    char buffer[10];
    itoa(num, buffer, 10);
    UART_printString(buffer);
}