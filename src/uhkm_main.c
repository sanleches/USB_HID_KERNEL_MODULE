// SPDX-License-Identifier: GPL-2.0
/*
 * =============================================================================
 * USB HID Kernel Module Template - Entry Point
 * =============================================================================
 *
 * Owns module metadata, HID device matching, and registration with the Linux HID
 * core. Keep this file small: real device behavior belongs in the HID callback,
 * device-state, and report-parser modules.
 */

#include <linux/hid.h>
#include <linux/module.h>

#include "uhkm_config.h"
#include "uhkm_debugfs.h"
#include "uhkm_hid.h"

// -----------------------------------------------------------------------------
// HID Device Match Table
// -----------------------------------------------------------------------------

static const struct hid_device_id uhkm_hid_ids[] = {
    { HID_USB_DEVICE(UHKM_USB_VENDOR_ID, UHKM_USB_PRODUCT_ID) },
    { }
};
MODULE_DEVICE_TABLE(hid, uhkm_hid_ids);

// -----------------------------------------------------------------------------
// HID Driver Registration Object
// -----------------------------------------------------------------------------

static struct hid_driver uhkm_hid_driver = {
    .name = UHKM_DRIVER_NAME,
    .id_table = uhkm_hid_ids,
    .probe = uhkm_hid_probe,
    .remove = uhkm_hid_remove,
    .raw_event = uhkm_hid_raw_event,
    .input_mapping = uhkm_hid_input_mapping,
    .input_configured = uhkm_hid_input_configured,
};

// -----------------------------------------------------------------------------
// Module Lifecycle
// -----------------------------------------------------------------------------

static int __init uhkm_init(void)
{
    int ret;

    ret = uhkm_debugfs_init();
    if (ret)
        return ret;

    ret = hid_register_driver(&uhkm_hid_driver);
    if (ret) {
        uhkm_debugfs_exit();
        return ret;
    }

    pr_info("%s: registered HID driver for %04x:%04x\n",
            UHKM_MODULE_NAME, UHKM_USB_VENDOR_ID, UHKM_USB_PRODUCT_ID);

    return 0;
}

static void __exit uhkm_exit(void)
{
    hid_unregister_driver(&uhkm_hid_driver);
    uhkm_debugfs_exit();

    pr_info("%s: unregistered HID driver\n", UHKM_MODULE_NAME);
}

module_init(uhkm_init);
module_exit(uhkm_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Santiago Ugarte");
MODULE_DESCRIPTION("Template USB HID kernel module");
