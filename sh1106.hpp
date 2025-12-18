#pragma once

#include "pico/stdlib.h"
#include "hardware/spi.h"

class sh1106 {
    public:
        static const int DISPLAY_WIDTH = 128;
        static const int DISPLAY_HEIGHT = 64;
        sh1106(spi_inst_t *spi, uint rx, uint tx, uint sck, uint cs, uint dc, uint reset);
        unsigned char* getRawBuffer();
        void draw();

    private:
        spi_inst_t *spi;
        uint rx;
        uint tx;
        uint sck;
        uint cs;
        uint dc;
        uint reset;

        unsigned char buffer[DISPLAY_WIDTH * (DISPLAY_HEIGHT/8)] = {};

        void moveCursor(unsigned char x, unsigned char y);

        const unsigned char CHARGE_PUMP_ON = 0x32;
        const unsigned char CONTRAST_CONTROL = 0x81;
        const unsigned char REMAP_SEGMENT_NORMAL = 0xA0;
        const unsigned char REMAP_SEGMENT_REVERSE = 0xA1;
        const unsigned char DISPLAY_POWER_NORMAL = 0xA4;
        const unsigned char DISPLAY_POWER_FORCE = 0xA5;
        const unsigned char DISPLAY_INVERT_OFF = 0xA6;
        const unsigned char DISPLAY_INVERT_ON = 0xA7;
        const unsigned char DC_DC_CONTORL = 0xAD;
        const unsigned char DC_DC_ON = 0x8B;
        const unsigned char DC_DC_SLEEP = 0x8A;
        const unsigned char DISPLAY_OFF = 0xAE;
        const unsigned char DISPLAY_ON = 0xAF;
        const unsigned char OSC_FREQ_MODE = 0xD5;
        const unsigned char MULTIPLEX_ROT_MODE = 0xA8;
        const unsigned char DISPLAY_OFFSET_MODE = 0xD3;
        const unsigned char START_LINE = 0x40;
        const unsigned char SCAN_DIR_HTL = 0xC8; // High to low
        const unsigned char SCAN_DIR_LTH = 0xC0; // Low to highs
        const unsigned char COM_PADS_MODE = 0xDA;
        const unsigned char COM_PADS_SEQUENTIAL = 0x02;
        const unsigned char COM_PADS_ALTENATIVE = 0x12;
        const unsigned char CHARGE_MODE = 0xD9;
        const unsigned char VCOM_MODE = 0xDB;
        const unsigned char VPP_SET = 0x30; // WARN: must use binary or
};