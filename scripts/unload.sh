#!/usr/bin/env bash
# Unload helper for local development.

set -euo pipefail

MODULE_NAME="${MODULE_NAME:-usb_hid_kernel_module}"

sudo rmmod "${MODULE_NAME}"
printf 'Unloaded %s.\n' "${MODULE_NAME}"
