# Architecture

This template is organized around one rule: each file owns one reason to change.

## Module Flow

```text
module_init()
  |-- uhkm_debugfs_init()
  `-- hid_register_driver()
       `-- uhkm_hid_probe()
            |-- hid_parse()
            |-- uhkm_device_create()
            |-- hid_hw_start()
            `-- uhkm_debugfs_create()

USB interrupt report arrives
  `-- uhkm_hid_raw_event()
       `-- uhkm_report_handle_input()
            `-- uhkm_device_update_buttons()

Driver needs to send output
  `-- uhkm_output_set_leds()
       |-- uhkm_device_update_leds()
       `-- hid_hw_output_report()

device disconnects or module unloads
  `-- uhkm_hid_remove()
       |-- uhkm_debugfs_remove()
       |-- hid_hw_stop()
       `-- uhkm_device_destroy()
```

## File Responsibilities

| File | Responsibility |
|------|----------------|
| `src/uhkm_main.c` | Module metadata, HID device table, driver registration |
| `src/uhkm_hid.c` | Linux HID callback glue and hardware lifecycle ordering |
| `src/uhkm_device.c` | Per-device allocation, ownership, counters, and state updates |
| `src/uhkm_report.c` | Decode HID reports into generic driver state |
| `src/uhkm_output.c` | Build and send placeholder HID output reports |
| `src/uhkm_debugfs.c` | Optional development-time observability |
| `include/uhkm_config.h` | IDs, report constants, and string names |

## Driver Model

This project uses the Linux HID subsystem, not a raw `usb_driver`. That is the correct starting point for most USB HID devices because HID parsing, interrupt endpoint setup, report dispatch, and input integration are already provided by the kernel.

Use a raw `usb_driver` only if the device is not actually HID, the HID descriptor is unusable, or the driver intentionally bypasses the HID subsystem.

## Ownership Rules

- `struct hid_device` is owned by the HID core.
- `struct uhkm_device` is allocated in `uhkm_hid_probe()` and stored with `hid_set_drvdata()`.
- `struct uhkm_device` is destroyed only from `uhkm_hid_remove()` after debugfs entries are removed and hardware is stopped.
- Report parsing should not sleep unless the callback path is changed to defer work to a workqueue.

## Locking Model

The template uses a mutex around generic state updates. This is intentionally conservative and easy to understand. Before adding high-frequency behavior, decide whether the state should move to atomics, spinlocks, RCU, or a workqueue.

Do not add locking casually. First identify which contexts access the data: probe/remove, raw HID callback, debugfs reads, input callbacks, timers, or workqueues.
