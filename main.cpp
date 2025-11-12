#include <stdlib.h>

#include "pico/stdlib.h"
#include "hardware/spi.h"

#include "bsp/board_api.h"
#include "tusb.h"

#include "ws2812.h"

#include "sh1106.hpp"
#include "usb_descriptors.h"
#include "tusb_config.h"
#include "usbTasks.h"

#define blit_pixel unsigned char
#include "blit32.h"

const uint8_t keymap[] = {
    HID_KEY_7, HID_KEY_8, HID_KEY_9,
    HID_KEY_4, HID_KEY_5, HID_KEY_6,
    HID_KEY_1, HID_KEY_2, HID_KEY_3,
    HID_KEY_BACKSPACE, HID_KEY_0, HID_KEY_PERIOD
};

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
    char text[10][128] = {
        "NumPad         7 8 9 ",
        "               4 5 6 ",
        "               1 2 3 ",
        "               B 0 . "
    };
    unsigned char preBuf[sh1106::DISPLAY_HEIGHT*sh1106::DISPLAY_WIDTH] = {};
    for(int i = 0; i < 10; i++) {
        blit32_TextNExplicit(preBuf, 1, 1, 128, 64, 1, 0, i*7, 128, text[i]);
    }
    for(int h = 0; h < sh1106::DISPLAY_HEIGHT; h+=8) {
        // int h = 0;
        for(int w = 0; w < sh1106::DISPLAY_WIDTH; w++) {
            // Something is up with the constants in here.
            // It can do the first line successfully but not any subsequent ones
            buffer[w+(h*16)] = preBuf[w+(h*128)] |
                        preBuf[w+(h*128)+128] << 1 |
                        preBuf[w+(h*128)+256] << 2 |
                        preBuf[w+(h*128)+384] << 3 |
                        preBuf[w+(h*128)+512] << 4 |
                        preBuf[w+(h*128)+640] << 5 |
                        preBuf[w+(h*128)+768] << 6 |
                        preBuf[w+(h*128)+896] << 7;
        }
    }

    // const unsigned char PAT_A = 0b01010101;
    // const unsigned char PAT_B = 0b10101010;
    // // const unsigned char zero = 0;

    // for(int i = 0; i < (display.DISPLAY_HEIGHT/8)*display.DISPLAY_WIDTH; i++) {
    //     buffer[i] = i % 2 ? PAT_A : PAT_B;
    // }
    
    board_init();
    tud_init(BOARD_TUD_RHPORT);
    if(board_init_after_tusb) {
        board_init_after_tusb();
    }

    // bool ledState = false;
    bool prevKeys[12] = {};
    bool currentKeys[12] = {};
    int nextDispChange = delayed_by_ms(get_absolute_time(), 500);
    while (true) {
        uint8_t transmitKeys[6] = {};
        int currentTransmitNum = 0;

        lights.clear();

        for(int i = 0; i < 12; i++) {
            prevKeys[i] = currentKeys[i];
            currentKeys[i] = !gpio_get(i+1);
            if(prevKeys[i] == currentKeys[i] && currentKeys[i] == true) {
                lights.setPixelColor(i, 64, 16, 255);
                if(keymap[i] != 0) {
                    transmitKeys[currentTransmitNum++] = keymap[i];
                }
            }
        }

        tud_task();
        hid_task(transmitKeys);
        lights.show();
         
        // gpio_put(PICO_DEFAULT_LED_PIN, ledState = !ledState);
        // if(absolute_time_min(get_absolute_time(), nextDispChange) == nextDispChange) {
        //     nextDispChange = delayed_by_ms(get_absolute_time(), 500);
        //     for(int i = 0; i < (display.DISPLAY_HEIGHT/8)*display.DISPLAY_WIDTH; i++) {
        //         buffer[i] = ~buffer[i];
        //     }
        // }
        display.draw();
    }
}