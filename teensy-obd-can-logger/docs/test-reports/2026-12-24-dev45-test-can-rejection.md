# SkiDrive dev45-test | CAN idle freeze rejection

2026-12-24 · Operator bench observation followed by a read-only USB check · FAIL to start fault injection

## Setup and expectation

SkiDrive_1757338 on COM8, 1.2.1-dev45-test, USB-only power, disconnected CAN, OLED showing CAN / NO TRAFFIC. A running passive capture should accept freeze when the guard and hardware are ready. A quiet bus alone should not reject it.

## Evidence and limits

The operator reported BENCH FREEZE REJECTED: active recording required. After Arduino released COM8, device_info confirmed CAN, SD mounted, OLED ready, no logging fault and zero SD failures, log drops and capture drops. At power_on_ms 361120, serial summaries showed zero frames seen, 336 SD writes and zero write failures. The session was active at inspection. The old rejection text combines multiple checks and cannot establish which failed at command time. No physical watchdog timeout or reset was demonstrated.

## Next action

Use the diagnostic bench build to query freeze_check after starting CAN, then verify watchdog enable and the retained marker before attempting a controlled stall. Preserve all protections.
