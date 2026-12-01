/*
 * SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 D-Modem Authors
 */
// The time limit on a reboot into the UF2 loader through USB (the vendor
// request REBOOT_UF2 of the sticks, and the BOOTSEL request of Raspberry
// Pi's reset interface, picotool reboot -u). The device accepts these
// requests only during the first PS_UF2_WINDOW_MS after it starts (power-up,
// the RESET button, or the watchdog). After that time, the device stalls
// the request. To load new firmware, connect the device again (or push
// RESET), then send the request in that time.
//
// Build with -DPS_UF2_REBOOT_ANYTIME=ON (CMake) to accept the requests at
// all times (the behaviour of firmware 0.1.0).
#pragma once
#include <stdbool.h>
#include "tusb.h"
#include "device/usbd_pvt.h"

#ifndef PS_UF2_WINDOW_MS
#define PS_UF2_WINDOW_MS 60000u
#endif

// Whether a reboot into the UF2 loader is permitted now: true during the
// first PS_UF2_WINDOW_MS after the device started (or always, with
// PS_UF2_REBOOT_ANYTIME).
bool usb_uf2_allowed(void);

// Raspberry Pi's reset interface driver (usb_reset_interface_driver of the
// SDK), with its BOOTSEL request refused when usb_uf2_allowed() is false.
// Its request to reboot into the application (RESET_REQUEST_FLASH) is not
// changed. Give it to TinyUSB in usbd_app_driver_get_cb().
usbd_class_driver_t usb_reset_guard_driver(void);
