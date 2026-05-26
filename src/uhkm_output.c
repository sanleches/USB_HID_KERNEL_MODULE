// SPDX-License-Identifier: GPL-2.0
/*
 * =============================================================================
 * USB HID Kernel Module Template - Output Reports
 * =============================================================================
 *
 * Owns host-to-device HID reports. The current implementation is a placeholder
 * LED-style report so the project has an obvious extension point for commands,
 * LEDs, feature reports, or device configuration.
 */

#include <linux/errno.h>
#include <linux/hid.h>

#include "uhkm_config.h"
#include "uhkm_device.h"
#include "uhkm_output.h"

// -----------------------------------------------------------------------------
// Placeholder Output Command
// -----------------------------------------------------------------------------

int uhkm_output_set_leds(struct uhkm_device *udev, u8 led_mask)
{
    u8 report[UHKM_OUTPUT_WITH_ID_SIZE] = {
        UHKM_OUTPUT_REPORT_ID,
        led_mask,
    };
    int ret;

    if (!udev || !udev->hdev)
        return -ENODEV;

    /*
     * Replace this with the exact transfer required by the real device. Some
     * devices need hid_hw_request() with HID_REQ_SET_REPORT instead.
     */
    ret = hid_hw_output_report(udev->hdev, report, sizeof(report));
    if (ret < 0)
        return ret;

    uhkm_device_update_leds(udev, led_mask);
    return 0;
}
