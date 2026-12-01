/*
 * SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 D-Modem Authors
 */
// The time limit on a reboot into the UF2 loader through USB: see
// usb_reset_guard.h.
#include "pico/time.h"
#include "pico/usb_reset.h"
#include "pico/usb_reset_interface.h"
#include "usb_reset_guard.h"

bool usb_uf2_allowed(void) {
#if PS_UF2_REBOOT_ANYTIME
    return true;
#else
    // (64-bit microseconds since boot: no wrap)
    return time_us_64() < (uint64_t)PS_UF2_WINDOW_MS * 1000u;
#endif
}

// The reset interface's control requests: BOOTSEL stalls outside the time
// limit; all other requests go to the SDK's handler.
static bool guard_control_xfer_cb(uint8_t rhport, uint8_t stage, const tusb_control_request_t *r) {
    if (stage == CONTROL_STAGE_SETUP && r->bRequest == RESET_REQUEST_BOOTSEL && !usb_uf2_allowed())
        return false;
    return usb_reset_interface_driver.control_xfer_cb(rhport, stage, r);
}

usbd_class_driver_t usb_reset_guard_driver(void) {
    usbd_class_driver_t d = usb_reset_interface_driver;
    d.control_xfer_cb = guard_control_xfer_cb;
    return d;
}
