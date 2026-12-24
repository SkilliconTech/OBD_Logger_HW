# Windows configuration generator

Export version 2 UTF-8 JSON to /CONFIG/config_obd.json or /CONFIG/config_can.json. Starting with 1.2.1-dev35, allow 65536 bytes (64 KiB) per file, including whitespace, and up to 992 distinct OBD requests. For dev16 through dev34 keep the previous limits of 32768 bytes and 256 entries. For dev15 use 8192 bytes and 64 entries.

- `version` identifies the configuration format: integer `1` for legacy OBD or `2` with `operating_mode` set to `obd` or `can`. CAN mode has no request list; see [dual-mode integration](docs/dual-mode-software-handoff.md).
- `bitrate` is one of `125000`, `250000`, `500000`, or `1000000`. `address_bits` is `11` or `29`.
- `tx_id` and `rx_id` are quoted hexadecimal strings without `0x`. For functional requests use `7DF` for 11-bit or `18DB33F1` for 29-bit, with `rx_id` set to `"0"`. For a physical request use distinct, in-range IDs and a nonzero receive ID. The transmit ID cannot be the functional ID in that case.
- `startup_delay_ms` accepts 0–600000. `run_duration_ms` accepts 0 for continuous operation, or 1000–86400000. `response_timeout_ms` must be 70 when supplied. Use integers for all timings.
- For manual OBD polling, export 1–992 unique entries such as {"request":"01 0C"}. Omit interval_ms. Use compact JSON if formatting exceeds the byte limit. For automatic polling, omit requests or use an empty array in a valid OBD file. CAN must omit requests.
- Use `01 PID`, `02 PID FRAME`, `06 ID`, `09 INFO_TYPE`, or the single-byte services `03`, `07`, and `0A`. Leave disabled requests out of the export. Mode 04 is controlled by the logger's button and is outside this file format.

The template requests RPM, vehicle speed, stored fault codes, and VIN. The logger checks vehicle support for applicable requests during discovery. The template is a starting point for the generator and does not establish that every vehicle supports these requests.

Missing or invalid files do not trigger automatic polling. The logger handles one OBD transaction at a time. For lists above 256, it skips the per-ECU USB discovery debug table and keeps individual PID_FILTER decisions in the log. Unknown support remains eligible in manual mode.
