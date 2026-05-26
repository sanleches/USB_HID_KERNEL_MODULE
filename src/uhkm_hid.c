// SPDX-License-Identifier: GPL-2.0
/*
 * =============================================================================
 * USB HID Kernel Module Template - HID Callback Glue
 * =============================================================================
 *
 * This file owns the Linux HID callback lifecycle. Keep callbacks thin and
 * delegate parsing/state work to the modules that own those responsibilities.
 */

#include <linux/errno.h>
#include <linux/hid.h>
#include <linux/module.h>

#include "uhkm_debugfs.h"
#include "uhkm_device.h"
#include "uhkm_hid.h"
#include "uhkm_report.h"

// -----------------------------------------------------------------------------
// Probe and Remove
// -----------------------------------------------------------------------------

int uhkm_hid_probe(struct hid_device *hdev, const struct hid_device_id *id)
{
    struct uhkm_device *udev;
    int ret;

    (void)id;

    /*
     * Let the HID core parse the descriptor first. If this fails, the driver
     * should not claim the device because report layout is unknown.
     */
    ret = hid_parse(hdev);
    if (ret)
        return ret;

    udev = uhkm_device_create(hdev);
    if (!udev)
        return -ENOMEM;

    hid_set_drvdata(hdev, udev);

    /*
     * HID_CONNECT_DEFAULT keeps normal HID/input behavior wired up while the
     * template observes raw reports. Adjust this once the real policy is known.
     */
    ret = hid_hw_start(hdev, HID_CONNECT_DEFAULT);
    if (ret)
        goto err_destroy_device;

    ret = uhkm_debugfs_create(udev);
    if (ret)
        hid_warn(hdev, "debugfs setup failed: %d\n", ret);

    hid_info(hdev, "USB HID template device attached\n");
    return 0;

err_destroy_device:
    hid_set_drvdata(hdev, NULL);
    uhkm_device_destroy(udev);
    return ret;
}

void uhkm_hid_remove(struct hid_device *hdev)
{
    struct uhkm_device *udev = hid_get_drvdata(hdev);

    uhkm_debugfs_remove(udev);
    hid_hw_stop(hdev);

    hid_set_drvdata(hdev, NULL);
    uhkm_device_destroy(udev);

    hid_info(hdev, "USB HID template device removed\n");
}

// -----------------------------------------------------------------------------
// HID Event Hooks
// -----------------------------------------------------------------------------

int uhkm_hid_raw_event(struct hid_device *hdev, struct hid_report *report,
                       u8 *data, int size)
{
    struct uhkm_device *udev = hid_get_drvdata(hdev);

    if (!udev)
        return 0;

    return uhkm_report_handle_input(udev, report, data, size);
}

int uhkm_hid_input_mapping(struct hid_device *hdev, struct hid_input *hi,
                           struct hid_field *field, struct hid_usage *usage,
                           unsigned long **bit, int *max)
{
    /*
     * Return 0 to leave default HID input mapping in place. Return a positive
     * value to claim a mapping, or a negative errno for hard failures.
     */
    (void)hdev;
    (void)hi;
    (void)field;
    (void)usage;
    (void)bit;
    (void)max;

    return 0;
}

int uhkm_hid_input_configured(struct hid_device *hdev, struct hid_input *hi)
{
    /*
     * This is where real drivers can set input device names, capabilities, or
     * per-input private state after HID input devices are created.
     */
    (void)hdev;
    (void)hi;

    return 0;
}
