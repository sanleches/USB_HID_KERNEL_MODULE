// SPDX-License-Identifier: GPL-2.0
/*
 * =============================================================================
 * USB HID Kernel Module Template - Report Parser
 * =============================================================================
 *
 * Converts raw HID report bytes into generic driver state. This template only
 * decodes a placeholder 32-bit button mask; replace the parser with the real
 * protocol once the device report format is finalized and documented.
 */

#include <linux/hid.h>
#include <linux/unaligned.h>

#include "uhkm_config.h"
#include "uhkm_device.h"
#include "uhkm_report.h"

// -----------------------------------------------------------------------------
// Input Report Parsing
// -----------------------------------------------------------------------------

static bool uhkm_report_has_id(u8 *data, int size)
{
    return size >= UHKM_INPUT_WITH_ID_SIZE && data[0] == UHKM_INPUT_REPORT_ID;
}

static bool uhkm_report_has_payload_only(int size)
{
    return size >= UHKM_INPUT_PAYLOAD_SIZE;
}

int uhkm_report_handle_input(struct uhkm_device *udev, struct hid_report *report,
                             u8 *data, int size)
{
    u32 button_mask;

    (void)report;

    if (!udev || !data || size <= 0)
        return 0;

    if (uhkm_report_has_id(data, size)) {
        button_mask = get_unaligned_le32(&data[1]);
    } else if (uhkm_report_has_payload_only(size)) {
        button_mask = get_unaligned_le32(&data[0]);
    } else {
        uhkm_device_note_malformed_report(udev);
        return 0;
    }

    uhkm_device_update_buttons(udev, button_mask);
    return 0;
}
