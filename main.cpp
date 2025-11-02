#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "sh1106.hpp"
#include "ws2812.h"

int main() {
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    sh1106 display{
        spi_default,
        PICO_DEFAULT_SPI_RX_PIN,
        PICO_DEFAULT_SPI_TX_PIN,
        PICO_DEFAULT_SPI_SCK_PIN,
        ADAFRUIT_MACROPAD_DISPLAY_OLED_CS_PIN,
        ADAFRUIT_MACROPAD_DISPLAY_OLED_DC_PIN,
        ADAFRUIT_MACROPAD_DISPLAY_OLED_RESET_PIN
    };

    stdio_init_all();

    WS2812 lights{12, ADAFRUIT_MACROPAD_NEOPIXEL_PIN};
    lights.begin();
    for(int i = 0; i < 12; i++) {
        lights.setPixelColor(i, (i%3)*255, ((i+1)%3)*255, ((i+2)%3)*255);
    }
    lights.show();
    sleep_ms(500);
    lights.clear();
    lights.show();

    unsigned char* buffer = display.getRawBuffer();
    const unsigned char PAT_A = 0b01010101;
    const unsigned char PAT_B = 0b10101010;
    // const unsigned char zero = 0;

    for(int i = 0; i < display.DISPLAY_HEIGHT*display.DISPLAY_WIDTH; i++) {
        buffer[i] = i % 2 ? PAT_A : PAT_B;
    }

    bool ledState = false;
    while (true) {
        printf("Hello, world!\n");
         
        gpio_put(PICO_DEFAULT_LED_PIN, ledState = !ledState);
        for(int i = 0; i < display.DISPLAY_HEIGHT*display.DISPLAY_WIDTH; i++) {
            buffer[i] = ~buffer[i];
        }
        display.draw();

        sleep_ms(500);
    }
}
