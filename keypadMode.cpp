#include "keypadMode.hpp"

uint8_t* KeypadMode::task(uint8_t* toTransmit, bool activeKeys[12], int encCount, sh1106 display, WS2812 lights) {
    unsigned char preBuf[sh1106::DISPLAY_HEIGHT*sh1106::DISPLAY_WIDTH] = {};

    memset(preBuf, 0, sizeof(preBuf));

    for(int i = 0; i < 10; i++) {
        blit32_TextNExplicit(preBuf, 1, 1, 128, 64, 1, 0, i*7, 128, (layer == Default ? defaultText : L2Text).at(i).c_str());
    }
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

    lights.clear();
    int currentTransmitNum = 0;
    for(int i = 0; i < 12 && currentTransmitNum < 6; i++) {
        if(i == 9) {continue;}
        if(activeKeys[i]) {
            toTransmit[currentTransmitNum++] = (layer == Default ? keymap : keymapL2)[i];
        }
    }
    return toTransmit;
}
