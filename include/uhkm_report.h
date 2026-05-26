/* SPDX-License-Identifier: GPL-2.0 */
#ifndef UHKM_REPORT_H
#define UHKM_REPORT_H

/*
 * =============================================================================
 * HID Report Parser API
 * =============================================================================
 *
 * Report parsing is isolated so device behavior can evolve without rewriting
 * probe/remove or kernel subsystem registration code.
 */

#include <linux/hid.h>
#include <linux/types.h>

struct uhkm_device;

int uhkm_report_handle_input(struct uhkm_device *udev, struct hid_report *report,
                             u8 *data, int size);

#endif /* UHKM_REPORT_H */
