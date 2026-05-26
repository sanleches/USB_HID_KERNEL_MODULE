# HID Report Protocol

This file documents the placeholder protocol assumed by the template. Replace it with the real HID report format for your device before implementing production behavior.

## Device Identity

| Field | Placeholder |
|-------|-------------|
| Vendor ID | `0x6666` |
| Product ID | `0x0001` |
| HID usage page | Vendor-defined |

## Input Report Placeholder

The template assumes one input report containing a little-endian button bitmask.

| Byte | Meaning |
|------|---------|
| `0` | Report ID, expected `0x01` when present |
| `1..4` | 32-bit little-endian button mask |

Some HID paths pass the report ID as byte `0`; others may pass only payload bytes. The parser skeleton accepts both forms so the template is easy to adapt while the exact host path is being verified.

## Button Mask Placeholder

| Bit | Meaning |
|-----|---------|
| `0` | Button 0 pressed when set |
| `1` | Button 1 pressed when set |
| `...` | Continue for device-specific buttons |
| `31` | Button 31 pressed when set |

## Output Report Placeholder

The template includes one generic output helper for a one-byte LED-style mask.

| Byte | Meaning |
|------|---------|
| `0` | Report ID, placeholder `0x02` |
| `1` | Placeholder LED/output bitmask |

Replace this section before using output reports with real hardware. Document:

- report ID
- payload length
- byte and bit layout
- whether the request is interrupt OUT, feature report, or control transfer
- expected device response or timeout behavior

## Parser Checklist

- Check `size` before reading any byte.
- Check report ID before interpreting payload.
- Treat unknown reports as ignored, not fatal.
- Keep malformed-report counters for debugging.
- Do not sleep in `raw_event()` unless work is deferred.
