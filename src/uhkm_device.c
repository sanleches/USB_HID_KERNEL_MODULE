// SPDX-License-Identifier: GPL-2.0
/*
 * =============================================================================
 * USB HID Kernel Module Template - Per-Device State
 * =============================================================================
 *
 * Centralizes allocation and mutation of per-device state. Keeping this logic
 * out of the HID callbacks makes it easier to add input devices, workqueues,
 * character devices, or other resources without duplicating lifetime rules.
 */

#include <linux/hid.h>
#include <linux/slab.h>

#include "uhkm_device.h"

// -----------------------------------------------------------------------------
// Allocation and Lifetime
// -----------------------------------------------------------------------------

struct uhkm_device *uhkm_device_create(struct hid_device *hdev)
{
    struct uhkm_device *udev;

    if (!hdev)
        return NULL;

    udev = kzalloc(sizeof(*udev), GFP_KERNEL);
    if (!udev)
        return NULL;

    udev->hdev = hdev;
    mutex_init(&udev->lock);

    scnprintf(udev->name, sizeof(udev->name), "%s-%04x:%04x",
              UHKM_DEVICE_NAME_PREFIX, hdev->vendor, hdev->product);

    hid_info(hdev, "allocated template device state '%s'\n", udev->name);

    return udev;
}

void uhkm_device_destroy(struct uhkm_device *udev)
{
    if (!udev)
        return;

    hid_info(udev->hdev, "freeing template device state '%s'\n", udev->name);
    kfree(udev);
}

// -----------------------------------------------------------------------------
// State Updates
// -----------------------------------------------------------------------------

void uhkm_device_note_malformed_report(struct uhkm_device *udev)
{
    if (!udev)
        return;

    mutex_lock(&udev->lock);
    udev->state.malformed_reports++;
    udev->state.last_report_time = ktime_get_boottime();
    mutex_unlock(&udev->lock);
}

void uhkm_device_update_buttons(struct uhkm_device *udev, u32 button_mask)
{
    if (!udev)
        return;

    mutex_lock(&udev->lock);
    udev->state.button_mask = button_mask;
    udev->state.input_reports++;
    udev->state.last_report_time = ktime_get_boottime();
    mutex_unlock(&udev->lock);
}

void uhkm_device_update_leds(struct uhkm_device *udev, u8 led_mask)
{
    if (!udev)
        return;

    mutex_lock(&udev->lock);
    udev->state.led_mask = led_mask;
    udev->state.output_reports++;
    mutex_unlock(&udev->lock);
}
