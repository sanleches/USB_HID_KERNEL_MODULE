/* SPDX-License-Identifier: GPL-2.0 */
#ifndef UHKM_DEBUGFS_H
#define UHKM_DEBUGFS_H

/*
 * =============================================================================
 * Debugfs Interface
 * =============================================================================
 *
 * Debugfs is optional development-time visibility. Never make production driver
 * correctness depend on debugfs files existing or being readable.
 */

struct uhkm_device;

int uhkm_debugfs_init(void);
void uhkm_debugfs_exit(void);

int uhkm_debugfs_create(struct uhkm_device *udev);
void uhkm_debugfs_remove(struct uhkm_device *udev);

#endif /* UHKM_DEBUGFS_H */
