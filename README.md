# USB HID Kernel Module Template

A clean, modular, heavily documented starter project for a Linux kernel module that handles a USB HID device.

This is a template, not a finished product driver. The code intentionally contains safe shells, generic state handling, and clear extension points where device-specific behavior should be added.

## Goals

- Match a USB HID device by vendor ID and product ID.
- Register a Linux HID driver with a clear probe/remove lifecycle.
- Keep transport, device state, report parsing, and debug visibility separated.
- Provide enough comments that future driver behavior can be added deliberately.
- Build as an out-of-tree module against the running kernel headers.

## Project Structure

```text
USB_HID_KERNEL_MODULE/
|-- Makefile                    # Out-of-tree kernel build wrapper
|-- Kbuild                      # Kernel object composition
|-- README.md                   # Project overview and quick start
|-- docs/
|   |-- ARCHITECTURE.md         # Module layout and call flow
|   |-- DEVELOPMENT.md          # Build, load, test, and extension workflow
|   `-- REPORT_PROTOCOL.md      # HID report assumptions and TODOs
|-- include/
|   |-- uhkm_config.h           # Central IDs, names, report sizes
|   |-- uhkm_debugfs.h          # Debugfs lifecycle API
|   |-- uhkm_device.h           # Per-device state API
|   |-- uhkm_hid.h              # HID driver callback API
|   |-- uhkm_output.h           # Output report helper API
|   `-- uhkm_report.h           # Report parser API
|-- scripts/
|   |-- load.sh                 # Optional local load helper
|   `-- unload.sh               # Optional local unload helper
`-- src/
    |-- uhkm_main.c             # Module init/exit and hid_driver registration
    |-- uhkm_hid.c              # probe/remove/raw_event callback glue
    |-- uhkm_device.c           # device allocation and state updates
    |-- uhkm_report.c           # HID input report decoding skeleton
    |-- uhkm_output.c           # HID output report skeleton
    `-- uhkm_debugfs.c          # optional debugfs observability shell
```

## Quick Start

Install matching kernel headers, then build:

```bash
make
```

Load the module manually:

```bash
sudo insmod usb_hid_kernel_module.ko
dmesg -w
```

Unload it:

```bash
sudo rmmod usb_hid_kernel_module
```

Clean generated artifacts:

```bash
make clean
```

## Configure Your Device

Edit `include/uhkm_config.h` before using this template with real hardware:

| Setting | Default | Meaning |
|---------|---------|---------|
| `UHKM_USB_VENDOR_ID` | `0x6666` | USB vendor ID matched by the HID driver |
| `UHKM_USB_PRODUCT_ID` | `0x0001` | USB product ID matched by the HID driver |
| `UHKM_INPUT_REPORT_ID` | `0x01` | Expected HID input report ID |
| `UHKM_OUTPUT_REPORT_ID` | `0x02` | Placeholder HID output report ID |
| `UHKM_BUTTON_COUNT` | `32` | Logical number of buttons in the template state |
| `UHKM_INPUT_REPORT_BYTES` | `4` | Button bitmask payload size |
| `UHKM_OUTPUT_REPORT_BYTES` | `1` | Placeholder output payload size |

## Extension Points

- `src/uhkm_report.c`: Parse real reports and convert them into driver state.
- `src/uhkm_output.c`: Send output or feature reports once the protocol is real.
- `src/uhkm_hid.c`: Decide which HID callbacks should claim, ignore, or forward events.
- `src/uhkm_device.c`: Add locks, queues, input devices, or character devices as needed.
- `src/uhkm_debugfs.c`: Expose safe debug state for development.
- `docs/REPORT_PROTOCOL.md`: Keep the hardware protocol documented as it evolves.

## Safety

Kernel modules execute in kernel space. A broken module can crash the machine. Test on development hardware or a VM, keep logs open with `dmesg -w`, and unload the module before rebuilding.
