/* SPDX-License-Identifier: GPL-2.0 */
#ifndef UHKM_CONFIG_H
#define UHKM_CONFIG_H

/*
 * =============================================================================
 * USB HID Kernel Module Template - Configuration
 * =============================================================================
 *
 * Keep all device identity and report-layout constants in this file. When the
 * real device protocol changes, update this header and docs/REPORT_PROTOCOL.md
 * together so code and documentation stay in sync.
 */

// -----------------------------------------------------------------------------
// Module and Device Identity
// -----------------------------------------------------------------------------

#define UHKM_MODULE_NAME         "usb_hid_kernel_module"
#define UHKM_DRIVER_NAME         "uhkm_hid"
#define UHKM_DEVICE_NAME_PREFIX  "uhkm"
#define UHKM_DEVICE_NAME_LEN     64

/*
 * Placeholder IDs. Replace these with the target USB HID device's VID/PID.
 */
#define UHKM_USB_VENDOR_ID       0x6666
#define UHKM_USB_PRODUCT_ID      0x0001

// -----------------------------------------------------------------------------
// HID Report Layout
// -----------------------------------------------------------------------------

#define UHKM_INPUT_REPORT_ID     0x01
#define UHKM_OUTPUT_REPORT_ID    0x02
#define UHKM_INPUT_REPORT_BYTES  4
#define UHKM_OUTPUT_REPORT_BYTES 1
#define UHKM_BUTTON_COUNT        32

/*
 * HID callbacks may receive either report ID + payload or payload only.
 */
#define UHKM_INPUT_WITH_ID_SIZE  (1 + UHKM_INPUT_REPORT_BYTES)
#define UHKM_INPUT_PAYLOAD_SIZE  UHKM_INPUT_REPORT_BYTES
#define UHKM_OUTPUT_WITH_ID_SIZE (1 + UHKM_OUTPUT_REPORT_BYTES)

#endif /* UHKM_CONFIG_H */
