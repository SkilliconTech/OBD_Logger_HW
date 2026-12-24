# Watchdog recovery during OBD recording

2026-12-24 | OBD bench | PASS for automatic recovery (operator report)

## Setup and expectation

The operator tested recovery in OBD mode. The last verified logger and build were SkiDrive_1757338 and 1.2.1-dev46-test. These were assumed unchanged for this run. The ECU source and traffic conditions were unspecified.

After a freeze, the watchdog should restart the logger in OBD mode without manual selection. Recording should resume in a new file with fresh PID requests and ECU replies. The previous log should remain readable up to its last saved data.

## Observation and evidence

The operator reported that recovery also worked during OBD recording. This confirms the observed recovery behavior only. No paired logs, CAN trace, USB counter readback or restart timing were supplied for this run. The three-reset cutoff was reported separately in the [CAN test](2026-12-24-dev46-can-watchdog-recovery.md).

## Next check

Compare the OBD logs before and after the restart. Check that the first file remains readable, the second has a different name and the new session contains fresh requests and matching ECU responses. Record any incomplete final line or missing data.
