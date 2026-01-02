#include <stdlib.h>

#include "pico/stdlib.h"
#include "hardware/spi.h"

#include "bsp/board_api.h"
#include "tusb.h"

#include "ws2812.h"
#include "quadrature_encoder.pio.h"

#include "sh1106.hpp"
#include "usb_descriptors.h"
#include "tusb_config.h"
#include "usbTasks.h"

#include "mode.hpp"
#include "keypadMode.hpp"

#include <string>
#define blit_pixel unsigned char
#include "blit32.h"

int main() {
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    // gpio_init_mask(0b0111111111111);
    // gpio_set_dir_in_masked(0b0111111111111);
    // Mask set pulls?
    for(int i = 0; i < 12; i ++) {
        gpio_init(i+1);
        gpio_set_dir(i+1, GPIO_IN);
        gpio_set_pulls(i+1, true, false);
    }

    (void)pio_add_program_at_offset(pio0, &quadrature_encoder_program, 0);
    quadrature_encoder_program_init(pio0, 17, 0);

    gpio_init(0);
    gpio_set_dir(0, GPIO_IN);
    gpio_set_pulls(0, true, false);

    sh1106 display{
        spi_default,
        PICO_DEFAULT_SPI_RX_PIN,
        PICO_DEFAULT_SPI_TX_PIN,
        PICO_DEFAULT_SPI_SCK_PIN,
        ADAFRUIT_MACROPAD_DISPLAY_OLED_CS_PIN,
        ADAFRUIT_MACROPAD_DISPLAY_OLED_DC_PIN,
        ADAFRUIT_MACROPAD_DISPLAY_OLED_RESET_PIN
    };

    WS2812 lights{12, ADAFRUIT_MACROPAD_NEOPIXEL_PIN};
    stdio_init_all();    
    lights.begin();
    gpio_put(PICO_DEFAULT_LED_PIN, true);
    for(int i = 0; i < 12; i++) {
        lights.setPixelColor(i, (i%3)*255, ((i+1)%3)*255, ((i+2)%3)*255);
    }
    lights.show();
    sleep_ms(500);
    gpio_put(PICO_DEFAULT_LED_PIN, false);
    lights.clear();
    lights.show();

    unsigned char* buffer = display.getRawBuffer();
    
    board_init();
    tud_init(BOARD_TUD_RHPORT);
    if(board_init_after_tusb) {
        board_init_after_tusb();
    }

    bool prevKeys[12] = {};
    bool currentKeys[12] = {};
    bool prevButton = gpio_get(0);
    bool currentButton = prevButton;
    int nextDispChange = delayed_by_ms(get_absolute_time(), 500);
    int oldEncCount = 0;
    int currEncCount = oldEncCount;

    Mode* currentMode;
    KeypadMode km{};
    currentMode = &km;

    while (true) {
        uint8_t transmitKeys[6] = {};
        int currentTransmitNum = 0;
        bool activeKeys[12] = {};

        for(int i = 0; i < 12; i++) {
            prevKeys[i] = currentKeys[i];
            currentKeys[i] = !gpio_get(i+1);
            if(prevKeys[i] == currentKeys[i] && currentKeys[i] == true) {
                lights.setPixelColor(i, 64, 16, 255);
                activeKeys[i] = true;
            }
        }

        if(prevButton == currentButton && currentButton == true) {
            
        }

        oldEncCount = currEncCount;
        currEncCount = quadrature_encoder_get_count()/4;

        currentMode->task(transmitKeys, activeKeys, currEncCount, display, lights);

        tud_task();
        hid_task(transmitKeys);
        lights.show();
         
        display.draw();
    }
}