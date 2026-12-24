# OBD watchdog test with the third freeze after five minutes

2026-12-24 | SkiDrive_1757338 | 1.2.1-dev46-test | OBD bench, run 2

## Setup and expectation

The operator confirmed two freezes within five minutes and a third after the first five minutes. When the oldest reset is outside the last 300 seconds and the second remains inside, the third reset should leave a count of two and allow OBD recovery.

## Evidence and result

PASS for resumed recording with a count of two, using operator-reported timing. File 04 starts a fresh session. Files 05, 06 and 07 link to their immediate predecessors and report counts 1, 2 and 2. File 07 identifies 06 as interrupted, rediscovers eight ECUs and resumes all 100 configured requests. See the [seven-log review](2026-12-24-dev46-obd-recovery-log-review.md).

## Limits and next action

This explains the repeated count of two. The logs use separate elapsed clocks and cannot independently measure the intervals between resets. For exact boundary validation, record reset times on one external clock and compare runs at 300 and 301 seconds from the first reset.
