# SkiDrive dev45 USB installation

**2026-12-24 | USB verification | PASS**

## Setup and expected result

SkiDrive_1757338 on COM8, SKIDRIVE_T41_PROTO_A, protocol 1. The operator confirmed USB only, CAN disconnected and SD transfers finished. Install 1.2.1-dev45 from dev43 with the standalone Teensy loader and verify unchanged identity, the target version and no reported faults.

## Evidence and result

The dev45 HEX matched the automated build report SHA-256:

`41DBBE0A4F9B80A89F43C52D8922EA66B05161F2CB18BF01B5E50829B32503F3`

Initial serial queries included a timeout without DTR and a missed preparation reply on reopening COM8. With DTR enabled and the port kept open, both device_info and update_status confirmed dev43 in SD mode and ready before the single programming operation. The only detected target was USB serial 17573380. The loader read 240640 bytes, found HalfKay, programmed and booted successfully.

After restart, both commands returned SkiDrive_1757338, 1.2.1-dev45, SKIDRIVE_T41_PROTO_A, protocol 1, operating_mode unknown and state not_prepared. SD mounted and OLED ready were true. Logging fault was false. SD failures, log drops and capture drops were zero.

## Limitations and next action

No CAN recording, display inspection or physical watchdog fault injection was performed. On an isolated bench using a test SD card and a separate test-only build, stall the foreground loop during recording and check two same-mode resumptions with new files, then SYSTEM ERROR without a fourth file on reset three within 300 seconds. Verify the sliding window outside 300 seconds in a separate run and restore standard dev45.
