# Development Workflow

## Build

```bash
make
```

Build with extra kernel warnings:

```bash
make check
```

Clean generated files:

```bash
make clean
```

## Load and Unload

Load manually:

```bash
sudo insmod usb_hid_kernel_module.ko
dmesg -w
```

Unload manually:

```bash
sudo rmmod usb_hid_kernel_module
```

The helper scripts in `scripts/` are intentionally thin wrappers around those commands.

## Confirm Device Matching

Check USB identity:

```bash
lsusb
```

Check HID devices:

```bash
ls -lh /sys/bus/hid/devices/
```

Inspect kernel messages:

```bash
dmesg -w
```

## Add Real Behavior Safely

1. Update `include/uhkm_config.h` with the real USB IDs and report constants.
2. Document the report in `docs/REPORT_PROTOCOL.md` before parsing it.
3. Add parsing in `src/uhkm_report.c` using bounds checks first.
4. Store decoded state through `src/uhkm_device.c` helpers.
5. Add output reports through `src/uhkm_output.c` only after documenting them.
6. Add user-visible behavior only after the internal state is correct.
7. Build with `make check` and review all warnings.

## Common Next Steps

- Register an input device for buttons, axes, or keys.
- Replace the placeholder LED/output-report helper with the real device command.
- Add a character device if user space needs a custom control channel.
- Add a workqueue if report processing becomes too expensive for callback context.
- Add tracepoints if debugfs is not enough for timing-sensitive debugging.

## Rules for This Template

- Keep hardware-specific constants in `uhkm_config.h`.
- Keep parsing logic in `uhkm_report.c`.
- Keep allocation and lifetime rules in `uhkm_device.c`.
- Keep kernel subsystem callbacks thin.
- Document every new report field before relying on it in code.
