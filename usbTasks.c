#include "usbTasks.h"

#include "pico/stdlib.h"
#include "pico/time.h"
#include "bsp/board.h"
#include "tusb.h"
#include "usb_descriptors.h"
#include "tusb_config.h"

void tud_mount_cb() {
    gpio_put(PICO_DEFAULT_LED_PIN, true);
}

void tud_umount_cb() {
    gpio_put(PICO_DEFAULT_LED_PIN, false);
}

void tud_suspend_cb(bool remote_wakeup_en) {
    gpio_put(PICO_DEFAULT_LED_PIN, false);
}

void tud_resume_cb() {
    gpio_put(PICO_DEFAULT_LED_PIN, true);
}

static void send_hid_report(uint8_t report_id, uint8_t keys[6]) {
    if(!tud_hid_ready() || (report_id != REPORT_ID_KEYBOARD /*&& report_id != REPORT_ID_CONSUMER_CONTROL*/)) {
        return;
    }

    // if(REPORT_ID_CONSUMER_CONTROL) {
    //     if((uint32_t)keys == 0 && (uint32_t)(keys+2) == 0) {
    //         tud_hid_report(REPORT_ID_CONSUMER_CONTROL, keys, 2);
    //     }
    // }else {
        // uint8_t keycode[6];
        tud_hid_keyboard_report(REPORT_ID_KEYBOARD, 0, keys);
    // }
}

void hid_task(uint8_t keys[6]) {
    const uint32_t USB_INTERVAL = 10;
    static uint32_t startTime = 0;

    // Timers?
    if(to_ms_since_boot(get_absolute_time()) - startTime < USB_INTERVAL) {
        return;
    }

    //TODO
    if(tud_suspended() && keys[0] != 0) {
        tud_remote_wakeup();
    }else {
        send_hid_report(REPORT_ID_KEYBOARD, keys);
    }
}

// void tud_hid_report_complete_cb(uint8_t instance, uint8_t const* report, uint16_t len) {
//     (void)instance;
//     (void)len;

//     uint8_t nextReportId = report[0] + 1;

//     if(nextReportId < REPORT_ID_COUNT) {
//         send_hid_report(nextReportId);
//     }
// }

//Fuckin exercise left to reader type bullshit
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen) {
    // TODO not Implemented
    (void) instance;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) reqlen;

    return 0;
}

void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t const* buffer, uint16_t bufsize) {
    (void)instance;

    if(report_type == HID_REPORT_TYPE_OUTPUT) {
        if(report_id == REPORT_ID_KEYBOARD) {
            if(bufsize < 1) {
                return;
            }
        }
    }
}