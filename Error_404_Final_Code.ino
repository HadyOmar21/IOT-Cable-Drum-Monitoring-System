extern "C" {
  #include "uart.h"
  #include "lm35.h"
  #include "mpu6050.h"
  #include "i2c.h"
  #include "lcd.h"
}
#include "gps.h"

#include <SoftwareSerial.h>

// ESP8266 communication (RX, TX)
SoftwareSerial espSerial(10, 11);

unsigned long prevTime = 0;
unsigned long prevSensor = 0;

float wire_filtered = 0.0f;
const float alpha = 0.2f;

float temp = 0.0f;
float wire_length = 0.0f;

const float drum_radius = 0.065f; // 6.5 cm

void setup() {
    UART_init(9600);        // Debug UART
    espSerial.begin(9600);  // ESP communication

    ADC_init();
    I2C_init();
    MPU6050_init();
    LCD_init();
    GPS_init(4, 3, 9600);

    delay(1000);

    MPU6050_calibrateGyro();

    UART_printString("System ready\r\n");
}

void loop() {
    GPS_update();

    unsigned long now = millis();

    // ---- Sensor update every 100 ms ----
    if (now - prevSensor >= 100) {

        float dt = (now - prevSensor) / 1000.0f;
        prevSensor = now;

        temp = LM35_getTemperature(0);
        float angle = MPU6050_getAngle(dt);

        // L = r * theta
        wire_length = drum_radius * angle;

        if (wire_length < 0.01f) {   // noise filter improvement
            wire_length = 0.0f;
        }

        // Low-pass filter
        wire_filtered = alpha * wire_length + (1.0f - alpha) * wire_filtered;

        // LCD display
        char lcd_buf[16];
        int wl_m  = (int)wire_filtered;
        int wl_mm = abs((int)((wire_filtered - wl_m) * 1000));

        sprintf(lcd_buf, "%d.%03d m", wl_m, wl_mm);
        LCD_setCursor(0, 0);
        LCD_print(lcd_buf);
    }

    // ---- Send data every 1 sec ----
    if (now - prevTime >= 1000) {
        prevTime = now;

        // ================== DEBUG (MULTI-LINE) ==================
        UART_printString("\r\n===== SYSTEM DATA =====\r\n");

        // Time
        UART_printString("Time: ");
        UART_printNumber(now / 1000);
        UART_printString(" s\r\n");

        // Temperature
        UART_printString("Temperature: ");
        UART_printNumber((int)temp);
        UART_printString(" C\r\n");

        // Wire Length
        UART_printString("Wire Length: ");
        int wl_m  = (int)wire_filtered;
        int wl_mm = abs((int)((wire_filtered - wl_m) * 1000));

        char wire_buf[16];
        sprintf(wire_buf, "%d.%03d m", wl_m, wl_mm);

        UART_printString(wire_buf);
        UART_printString("\r\n");

        // ================== ESP DATA (UNCHANGED FORMAT) ==================
        espSerial.print("T:");
        espSerial.print(temp);
        espSerial.print(",W:");
        espSerial.print(wire_filtered);

        // GPS
        if (GPS_hasFix()) {

            UART_printString("GPS: FIXED\r\n");

            double lat = GPS_getLatitude();
            double lon = GPS_getLongitude();

            char coord_buf[32];

            int lat_d = (int)lat;
            long lat_f = abs((long)((lat - lat_d) * 1000000L));

            int lon_d = (int)lon;
            long lon_f = abs((long)((lon - lon_d) * 1000000L));

            sprintf(coord_buf, "%d.%06ld", lat_d, lat_f);
            UART_printString("Latitude: ");
            UART_printString(coord_buf);
            UART_printString("\r\n");

            sprintf(coord_buf, "%d.%06ld", lon_d, lon_f);
            UART_printString("Longitude: ");
            UART_printString(coord_buf);
            UART_printString("\r\n");

            // Send to ESP
            espSerial.print(",LAT:");
            espSerial.print(lat, 6);
            espSerial.print(",LON:");
            espSerial.print(lon, 6);

        } else {
            UART_printString("GPS: NO FIX\r\n");
        }

        UART_printString("=======================\r\n");

        // End ESP message
        espSerial.print("\r\n");
    }
}