# SkiDrive dev45 recording recovery | Automated tests and build

- Date on build PC: 2026-12-23
- Source: AnuragShirodkar/Project-OBD-Logger f1a26eb91d92a64bf4a4503f219b07cbb9d1b496, firmware 1.2.1-dev45
- Setup: Windows, MinGW g++ C++11, test.ps1, Arduino CLI, Teensy 4.1 core 1.62.0, Serial + MTP. No logger upload, USB verification or CAN bench run.
- Result: PASS for host suite and target compilation only.

## Expected and observed

The recovery policy should require a watchdog reset and an intact recording record. It should retain the mode, check the configuration fingerprint, advance the file number and block automatic restart on the third reset within a rolling 300 seconds.

All 30 host test programs completed successfully. tests/test_recording_recovery.cpp checked both modes, no record, normal reset, fingerprint corruption, mode and fingerprint mismatches, filename construction, backwards time and sliding-window cases. Resets at 100 and 230 seconds permitted recovery. A third at 400 seconds blocked it. In the alternative at 401 seconds the first reset expired and the following reset at 530 seconds blocked recovery. Simultaneous timestamps also hit the limit.

## Build evidence

Teensy compilation succeeded. The compiler warned about strncpy truncation in the installed FlexCAN_T4.tpp at line 1363. Free RAM1 for locals was 93,568 bytes and free RAM2 was 461,088 bytes. Local HEX SHA-256:

`41DBBE0A4F9B80A89F43C52D8922EA66B05161F2CB18BF01B5E50829B32503F3`

## Limits and next action

The tests exercise the decision logic, not WDOG1, the retained SNVS registers, physical SD durability, OLED, or a real reset. The selected foreground stall timeout is nominally 12 seconds. Once enabled, WDOG1 uses its maximum timeout outside recording. Timed runs restart their duration and OBD restarts discovery. No interrupted Mode 04 request is restored. Unflushed data and traffic during reboot can be lost.

On an isolated simulator with a disposable SD card, use a bench-only foreground hang. Verify the reset source and retained time, two resumptions, SYSTEM ERROR with no traffic or new file on the third reset within five minutes, and expiry beyond the boundary. Check both modes, prior file integrity, recovery metadata, occupied filenames and rotation. Check ordinary resets, stop, SD transfers, slow media, altered configs, held button and update preparation. Confirm no Mode 04 replay. Do not inject faults on a vehicle.
