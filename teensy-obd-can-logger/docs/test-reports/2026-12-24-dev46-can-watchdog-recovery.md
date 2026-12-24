# CAN watchdog recovery and restart limit

2026-12-24 | SkiDrive_1757338 | 1.2.1-dev46-test | CAN bench | PASS (operator confirmation)

## Setup

USB-powered logger, CAN wiring disconnected, CAN mode showing NO TRAFFIC. The operator used the bench freeze command to exercise three watchdog resets within five minutes. The nominal watchdog period is 12 seconds.

## Expected and observed behavior

| Reset | Expected | Operator reported |
| --- | --- | --- |
| First | Resume CAN recording automatically in a new file | Confirmed |
| Second | Resume CAN recording again | Confirmed |
| Third within 300 seconds | Show SYSTEM ERROR and stop automatic recovery | Confirmed |

## Evidence and scope

The operator reported that recovery worked and confirmed all three steps when asked about these outcomes. The [pre-test check](2026-12-24-dev46-can-readiness.md) recorded file 3 and zero resets. COM8 was busy during the follow-up, so no independent post-test counter reading was available. No reset timings or SD file contents were independently verified. This run does not establish data retention under active traffic.

## Next action

Inspect the SD files for separate sessions and readable pre-reset logs. Test recovery during active OBD recording and separately check that resets older than five minutes no longer count toward the cutoff.
