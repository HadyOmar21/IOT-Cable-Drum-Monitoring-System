#include "lm35.h"

void ADC_init()
{
    // AVcc as reference (5V)
    ADMUX = (1 << REFS0);
    // Enable ADC + prescaler = 128
    ADCSRA = (1 << ADEN) | 
             (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t ADC_read(uint8_t channel)
{
    // Select channel
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    _delay_ms(2); // allow voltage to settle
    //  Dummy conversion 
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    // Real conversion
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));

    return ADC;
}

float LM35_getTemperature(uint8_t channel)
{
    uint32_t sum = 0;

    for (int i = 0; i < 10; i++)
    {
        sum += ADC_read(channel);
    }

    uint16_t adc_value = sum / 10;

    float voltage = adc_value * (5.0 / 1023.0);
    float temperature = voltage * 100.0;

    return temperature;
}