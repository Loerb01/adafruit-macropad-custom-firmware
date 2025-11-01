#include <sh1106.hpp>

#include <initializer_list>

sh1106::sh1106(spi_inst_t *spi, uint rx, uint tx, uint sck, uint cs, uint dc, uint reset) {
    this->spi = spi;
    this->rx = rx;
    this->tx = tx;
    this->sck = sck;
    this->cs = cs;
    this->dc = dc;
    this->reset = reset;

    // CS active low
    gpio_init(cs);
    gpio_set_dir(cs, GPIO_OUT);
    // Reset active low
    gpio_init(reset);
    gpio_set_dir(reset, GPIO_OUT);
    // Low for command
    gpio_init(dc);
    gpio_set_dir(dc, GPIO_OUT);

    // Speed captured from circuitpython displayio default value
    spi_init(spi, 1000000);
    gpio_set_function(rx, GPIO_FUNC_SPI);
    gpio_set_function(tx, GPIO_FUNC_SPI);
    gpio_set_function(sck, GPIO_FUNC_SPI);
    spi_set_format(spi, 8, SPI_CPOL_1, SPI_CPHA_1, SPI_MSB_FIRST);

    gpio_put(dc, true);
    gpio_put(cs, true);
    gpio_put(reset, false);
    sleep_ms(1);
    gpio_put(reset, true);
    gpio_put(dc, false);
    gpio_put(cs, false);
    unsigned char commands[] = {
        DISPLAY_OFF,
        OSC_FREQ_MODE, 0x80, // Osc div ratio (div 2, +15% clk ???)
        MULTIPLEX_ROT_MODE, 0x3F, // Multiplex ratio (63)
        DISPLAY_OFFSET_MODE, 0x00, // No offset, POR
        START_LINE | 0x00,     // Start line
        DC_DC_CONTORL, DC_DC_ON, // DC/DC On POR
        REMAP_SEGMENT_REVERSE,       // Segment (Vertical) remap
        SCAN_DIR_HTL,     // Scan (Horizontal) Decrement
        COM_PADS_MODE, COM_PADS_ALTENATIVE, // Com Pins
        CONTRAST_CONTROL, 0x8F, // Contrast = 0x8F
        CHARGE_MODE, 0x1F, // pre/dis charge period 2/2, POR
        VCOM_MODE, 0x40, // VCOM deselect level = 0.770? 1 according to datasheet ???
        VPP_SET | 0x3,    // VPP = 9V
        DISPLAY_INVERT_OFF,        // Normal Display
        DISPLAY_POWER_NORMAL,        // Display off, retain ram
        DISPLAY_ON,        // Display on
    };
    spi_write_blocking(spi, commands, sizeof(commands));
    gpio_put(dc, true);
    gpio_put(cs, true);
    sleep_ms(100);
}

unsigned char* sh1106::getRawBuffer() {
    return buffer;
}

void sh1106::draw() {
    for(size_t row = 0; row < 8; row++) {
        moveCursor(0, row);
        gpio_put(ADAFRUIT_MACROPAD_DISPLAY_OLED_CS_PIN, false);
        spi_write_blocking(spi, buffer+(128*row), 128);
        gpio_put(ADAFRUIT_MACROPAD_DISPLAY_OLED_CS_PIN, true);
    }
}

void sh1106::moveCursor(unsigned char x, unsigned char y) {
    gpio_put(ADAFRUIT_MACROPAD_DISPLAY_OLED_CS_PIN, false);
    gpio_put(ADAFRUIT_MACROPAD_DISPLAY_OLED_DC_PIN, false);
    x += 2;
    unsigned char coms[]= {
        0x00 | (x & 0x0F), // Column Address low bits
        0x10 | (x >> 4), // Column address high bits
        0xB0 | (y & 0x0F) //Page Address 
    };
    spi_write_blocking(spi, coms, sizeof(coms));
    gpio_put(ADAFRUIT_MACROPAD_DISPLAY_OLED_DC_PIN, true);
    gpio_put(ADAFRUIT_MACROPAD_DISPLAY_OLED_CS_PIN, true);
}