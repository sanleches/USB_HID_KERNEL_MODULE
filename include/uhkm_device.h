/* SPDX-License-Identifier: GPL-2.0 */
#ifndef UHKM_DEVICE_H
#define UHKM_DEVICE_H

/*
 * =============================================================================
 * Per-Device State
 * =============================================================================
 *
 * One uhkm_device exists for each matched HID device. Keep lifetime ownership
 * boring: allocate during probe, attach with hid_set_drvdata(), and free during
 * remove after hardware and debug surfaces are stopped.
 */

#include <linux/ktime.h>
#include <linux/mutex.h>
#include <linux/types.h>

#include "uhkm_config.h"

struct dentry;
struct hid_device;

struct uhkm_report_state {
    u32 button_mask;
    u8 led_mask;
    u64 input_reports;
    u64 output_reports;
    u64 malformed_reports;
    ktime_t last_report_time;
};

struct uhkm_device {
    struct hid_device *hdev;
    struct mutex lock;

    struct uhkm_report_state state;
    struct dentry *debugfs_dir;

    char name[UHKM_DEVICE_NAME_LEN];
};

struct uhkm_device *uhkm_device_create(struct hid_device *hdev);
void uhkm_device_destroy(struct uhkm_device *udev);

void uhkm_device_note_malformed_report(struct uhkm_device *udev);
void uhkm_device_update_buttons(struct uhkm_device *udev, u32 button_mask);
void uhkm_device_update_leds(struct uhkm_device *udev, u8 led_mask);

#endif /* UHKM_DEVICE_H */
