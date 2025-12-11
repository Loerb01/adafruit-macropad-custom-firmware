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
    HID_KEY_KEYPAD_7, HID_KEY_KEYPAD_8, HID_KEY_KEYPAD_9,
    HID_KEY_KEYPAD_4, HID_KEY_KEYPAD_5, HID_KEY_KEYPAD_6,
    HID_KEY_KEYPAD_1, HID_KEY_KEYPAD_2, HID_KEY_KEYPAD_3,
    HID_KEY_NONE,     HID_KEY_KEYPAD_0, HID_KEY_KEYPAD_DECIMAL
};

const uint8_t keymapL2[] {
    HID_KEY_BACKSPACE,        HID_KEY_KEYPAD_ADD,      HID_KEY_ENTER,
    HID_KEY_KEYPAD_MULTIPLY,  HID_KEY_KEYPAD_SUBTRACT, HID_KEY_KEYPAD_DIVIDE,
    HID_KEY_NONE,             HID_KEY_NONE,            HID_KEY_NONE,
    HID_KEY_NONE,             HID_KEY_NONE,            HID_KEY_NONE,
};

char* defaultText[10] = {
    "NumPad         7 8 9 ",
    "               4 5 6 ",
    "               1 2 3 ",
    "              L2 0 . "
};

char* L2Text[10] = {
    "Layer 2        B + R ",
    "               * - / ",
    "                     ",
    "                      "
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

    unsigned char preBuf[sh1106::DISPLAY_HEIGHT*sh1106::DISPLAY_WIDTH] = {};
    for(int i = 0; i < 10; i++) {
        blit32_TextNExplicit(preBuf, 1, 1, 128, 64, 1, 0, i*7, 128, defaultText[i]);
    }
    for(int h = 0; h < sh1106::DISPLAY_HEIGHT; h+=8) {
        for(int w = 0; w < sh1106::DISPLAY_WIDTH; w++) {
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
    
    board_init();
    tud_init(BOARD_TUD_RHPORT);
    if(board_init_after_tusb) {
        board_init_after_tusb();
    }

    bool prevKeys[12] = {};
    bool currentKeys[12] = {};
    int nextDispChange = delayed_by_ms(get_absolute_time(), 500);
    char** displayText = defaultText;
    const uint8_t* currentKeymap = keymap;
    while (true) {
        uint8_t transmitKeys[6] = {};
        int currentTransmitNum = 0;
        bool activeKeys[12] = {};

        lights.clear();
        memset(preBuf, 0, sizeof(preBuf));

        for(int i = 0; i < 12; i++) {
            prevKeys[i] = currentKeys[i];
            currentKeys[i] = !gpio_get(i+1);
            if(prevKeys[i] == currentKeys[i] && currentKeys[i] == true) {
                lights.setPixelColor(i, 64, 16, 255);
                activeKeys[i] = true;
            }
        }

        if(activeKeys[9]) {
            displayText = L2Text;
            currentKeymap = keymapL2;
        } else {
            displayText = defaultText;
            currentKeymap = keymap;
        }
        for(int i = 0; i < 10; i++) {
            blit32_TextNExplicit(preBuf, 1, 1, 128, 64, 1, 0, i*7, 128, displayText[i]);
        }
        for(int h = 0; h < sh1106::DISPLAY_HEIGHT; h+=8) {
            for(int w = 0; w < sh1106::DISPLAY_WIDTH; w++) {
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

        for(int i = 0; i < 12 && currentTransmitNum < 6; i++) {
            if(i == 9) {i++; continue;}
            if(activeKeys[i]) {
                transmitKeys[currentTransmitNum++] = currentKeymap[i];
            }
        }

        tud_task();
        hid_task(transmitKeys);
        lights.show();
         
        display.draw();
    }
}