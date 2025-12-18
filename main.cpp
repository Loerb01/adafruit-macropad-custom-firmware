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

// #include "mode.hpp"
// #include "keypadMode.hpp"

#define blit_pixel unsigned char
#include "blit32.h"
#include <string>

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

    gpio_init(0);
    gpio_init(17);
    gpio_init(18);
    gpio_set_dir(0, GPIO_IN);
    gpio_set_dir(17, GPIO_IN);
    gpio_set_dir(18, GPIO_IN);
    gpio_set_pulls(0, true, false);
    gpio_set_pulls(17, true, false);
    gpio_set_pulls(18, true, false);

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
    
    // board_init();
    // tud_init(BOARD_TUD_RHPORT);
    // if(board_init_after_tusb) {
    //     board_init_after_tusb();
    // }

    bool prevKeys[12] = {};
    bool currentKeys[12] = {};
    bool prevEnc[2] = {gpio_get(17), gpio_get(18)};
    bool currentEnc[2] = {gpio_get(17), gpio_get(18)};
    bool oldEnc[2] = {prevEnc[0], prevEnc[1]};
    bool prevButton = gpio_get(0);
    int nextDispChange = delayed_by_ms(get_absolute_time(), 500);
    int encCount = 0;

    // Mode* currentMode;
    // KeypadMode km{};
    // currentMode = &km;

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

        prevEnc[0] = currentEnc[0];
        prevEnc[1] = currentEnc[1];
        currentEnc[0] = gpio_get(17);
        currentEnc[1] = gpio_get(18);

        if(prevEnc[0] == currentEnc[0] && prevEnc[1] == currentEnc[1]) {
            if(oldEnc[0] != currentEnc[0] || oldEnc[1] != currentEnc[1]) {
                if(oldEnc[0] != currentEnc[0]) {
                    if(oldEnc[0] == currentEnc[1]) {
                        encCount--;
                    }
                }else if(currentEnc[0] == currentEnc[1]) {
                    encCount++;
                }
            }
            oldEnc[0] = currentEnc[0];
            oldEnc[1] = currentEnc[1];
        }

        // currentMode->task(transmitKeys, activeKeys, display, lights);
        
        unsigned char preBuf[sh1106::DISPLAY_HEIGHT*sh1106::DISPLAY_WIDTH] = {};
        blit32_TextNExplicit(preBuf, 1, 1, 128, 64, 1, 0, 0, 128, ((new std::string("Count: "))->append(std::to_string(encCount))).c_str());
        unsigned char* buffer = display.getRawBuffer();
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

        // tud_task();
        // hid_task(transmitKeys);
        lights.show();
         
        display.draw();
    }
}