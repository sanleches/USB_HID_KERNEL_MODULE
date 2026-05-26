/* SPDX-License-Identifier: GPL-2.0 */
#ifndef UHKM_OUTPUT_H
#define UHKM_OUTPUT_H

/*
 * =============================================================================
 * HID Output Report API
 * =============================================================================
 *
 * Keep host-to-device commands isolated from input report parsing. Real devices
 * often need strict ordering, retries, or feature-report handling; those details
 * belong behind this boundary.
 */

#include <linux/types.h>

struct uhkm_device;

int uhkm_output_set_leds(struct uhkm_device *udev, u8 led_mask);

#endif /* UHKM_OUTPUT_H */
