#!/usr/bin/env bash
# Load helper for local development.
#
# This script intentionally does not hide the real commands. It exists only to
# reduce typing while keeping the module lifecycle obvious.

set -euo pipefail

MODULE_NAME="${MODULE_NAME:-usb_hid_kernel_module}"
MODULE_FILE="${MODULE_FILE:-${MODULE_NAME}.ko}"

sudo insmod "${MODULE_FILE}"
printf 'Loaded %s. Watching kernel log; press Ctrl+C to stop watching.\n' "${MODULE_NAME}"
dmesg -w
