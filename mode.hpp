#pragma once

#include "ws2812.h"
#include "sh1106.hpp"

class Mode {
    public:
        virtual uint8_t* task(uint8_t* toTransmit, bool activeKeys[12], int encCount, sh1106 display, WS2812 lights) = 0; // Return any/all keys to be transmitted. Array must be of size 6
        char* nameString;
};