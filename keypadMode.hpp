#pragma once

#include "mode.hpp"
#include "tusb.h"
#include <vector>
#include <string>
#define blit_pixel unsigned char
#include "blit32.h"


class KeypadMode: public Mode {
    public:
        uint8_t* task(uint8_t* toTransmit, bool activeKeys[12], int encCount, sh1106 display, WS2812 lights) override;
        const char* nameString = "Keypad";

    private:
        std::vector<std::string> defaultText = {
            "NumPad         7 8 9 ",
            "               4 5 6 ",
            "               1 2 3 ",
            "              L2 0 . "
        };

        std::vector<std::string> L2Text = {
            "Layer 2        B + R ",
            "               * - / ",
            "                     "
        };

        enum Layer {
            Default,
            L2
        };

        Layer layer = Default;

        const uint8_t keymap[12] = {
            HID_KEY_KEYPAD_7, HID_KEY_KEYPAD_8, HID_KEY_KEYPAD_9,
            HID_KEY_KEYPAD_4, HID_KEY_KEYPAD_5, HID_KEY_KEYPAD_6,
            HID_KEY_KEYPAD_1, HID_KEY_KEYPAD_2, HID_KEY_KEYPAD_3,
            HID_KEY_NONE,     HID_KEY_KEYPAD_0, HID_KEY_KEYPAD_DECIMAL
        };

        const uint8_t keymapL2[12] = {
            HID_KEY_BACKSPACE,        HID_KEY_KEYPAD_ADD,      HID_KEY_ENTER,
            HID_KEY_KEYPAD_MULTIPLY,  HID_KEY_KEYPAD_SUBTRACT, HID_KEY_KEYPAD_DIVIDE,
            HID_KEY_NONE,             HID_KEY_NONE,            HID_KEY_NONE,
            HID_KEY_NONE,             HID_KEY_NONE,            HID_KEY_NONE,
        };
};