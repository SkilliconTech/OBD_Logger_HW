# Selective discovery recovery regression

**REG-DEV42 | 2026-12-17 | Automated tests passed**

## Objective

After partial startup discovery, retry each configured service whose base map was missing once. Preserve valid maps and keep the initial deadline at 70,000 microseconds.

## Setup and results

The host tests used simulated responders. The build target was Teensy 4.1 with Serial + MTP. Run `test.ps1` from the combined logger project. The initial discovery test compilation required an explicit initializer-list include. The corrected suite completed with exit code zero.

| Test | Expected and observed |
|---|---|
| Modes 01 and 02 silent, 06 and 09 answer | Retry 01 and 02 once. Retain both valid zero maps. |
| Advertised later range | Read 01 20 and retain the returned map. |
| Expected responders | Request 01 03 expects only 7EA. Freeze-frame RPM expects all eight. |
| Missing Mode 02 map after retry | Keep support unknown. Preserve a previously answered freeze-frame check. |
| Completely silent scan | Leave recovery to the existing connection probe. |
| Response cutoff | Accept 69,999 microseconds. Reject 70,000 and 70,001 microseconds. |

## Build evidence

The Teensy build completed with 184,296 bytes of code and 94,624 bytes free for local variables in RAM1. The compiler reported a string truncation warning in the FlexCAN_T4 library's error reporting code. The tests do not establish the behavior of that string on hardware.

## Next test

Delay the initial Mode 01 and 02 replies beyond 70 ms while allowing 06 and 09 to reply in time. Check for one COMM_DISCOVERY_RETRY event for each missing configured mode, then verify the responder list and polling intervals against CANking. Physical partial discovery remains unverified.
