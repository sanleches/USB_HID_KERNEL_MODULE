// SPDX-License-Identifier: GPL-2.0
/*
 * =============================================================================
 * USB HID Kernel Module Template - Debugfs
 * =============================================================================
 *
 * Provides simple development-time visibility into decoded state. Debugfs is not
 * a stable ABI; use sysfs, input devices, character devices, netlink, or ioctls
 * for interfaces that user space must rely on long term.
 */

#include <linux/debugfs.h>
#include <linux/err.h>

#include "uhkm_config.h"
#include "uhkm_debugfs.h"
#include "uhkm_device.h"

// -----------------------------------------------------------------------------
// Debugfs Root
// -----------------------------------------------------------------------------

static struct dentry *uhkm_debugfs_root;

int uhkm_debugfs_init(void)
{
    uhkm_debugfs_root = debugfs_create_dir(UHKM_MODULE_NAME, NULL);
    if (IS_ERR(uhkm_debugfs_root)) {
        uhkm_debugfs_root = NULL;
        return 0;
    }

    return 0;
}

void uhkm_debugfs_exit(void)
{
    debugfs_remove_recursive(uhkm_debugfs_root);
    uhkm_debugfs_root = NULL;
}

// -----------------------------------------------------------------------------
// Per-Device Debugfs Entries
// -----------------------------------------------------------------------------

int uhkm_debugfs_create(struct uhkm_device *udev)
{
    if (!udev || !uhkm_debugfs_root)
        return 0;

    udev->debugfs_dir = debugfs_create_dir(udev->name, uhkm_debugfs_root);
    if (IS_ERR(udev->debugfs_dir)) {
        udev->debugfs_dir = NULL;
        return 0;
    }

    /*
     * These files expose live fields directly for template simplicity. If the
     * state becomes more complex, replace direct files with seq_file callbacks
     * that take the right locks and format a coherent snapshot.
     */
    debugfs_create_x32("button_mask", 0444, udev->debugfs_dir,
                       &udev->state.button_mask);
    debugfs_create_u8("led_mask", 0444, udev->debugfs_dir,
                      &udev->state.led_mask);
    debugfs_create_u64("input_reports", 0444, udev->debugfs_dir,
                       &udev->state.input_reports);
    debugfs_create_u64("output_reports", 0444, udev->debugfs_dir,
                       &udev->state.output_reports);
    debugfs_create_u64("malformed_reports", 0444, udev->debugfs_dir,
                       &udev->state.malformed_reports);

    return 0;
}

void uhkm_debugfs_remove(struct uhkm_device *udev)
{
    if (!udev)
        return;

    debugfs_remove_recursive(udev->debugfs_dir);
    udev->debugfs_dir = NULL;
}
