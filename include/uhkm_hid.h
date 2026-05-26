/* SPDX-License-Identifier: GPL-2.0 */
#ifndef UHKM_HID_H
#define UHKM_HID_H

/*
 * =============================================================================
 * HID Callback API
 * =============================================================================
 *
 * src/uhkm_main.c registers these callbacks with the Linux HID core. The
 * callback implementations should stay thin and delegate real work to device
 * state and report parser modules.
 */

#include <linux/hid.h>

int uhkm_hid_probe(struct hid_device *hdev, const struct hid_device_id *id);
void uhkm_hid_remove(struct hid_device *hdev);

int uhkm_hid_raw_event(struct hid_device *hdev, struct hid_report *report,
                       u8 *data, int size);

int uhkm_hid_input_mapping(struct hid_device *hdev, struct hid_input *hi,
                           struct hid_field *field, struct hid_usage *usage,
                           unsigned long **bit, int *max);

int uhkm_hid_input_configured(struct hid_device *hdev, struct hid_input *hi);

#endif /* UHKM_HID_H */
