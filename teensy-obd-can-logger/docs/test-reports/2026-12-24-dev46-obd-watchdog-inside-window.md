# OBD watchdog test with three freezes inside five minutes

2026-12-24 | SkiDrive_1757338 | 1.2.1-dev46-test | OBD bench, run 1

## Setup and expectation

The operator confirmed three intentional freezes within five minutes during the first sequence. The logger should resume OBD after resets one and two, then stop automatic recovery and show SYSTEM ERROR on the third watchdog reset within 300 seconds.

## Evidence and result

Files 01–03 in the [seven-log review](2026-12-24-dev46-obd-recovery-log-review.md) show a fresh session and two linked recoveries with counts 1 and 2. File 04 starts a separate session without a recovery marker. This is consistent with the expected cutoff. No CAN traffic was saved in files 01–03.

## Limits and next action

Timing is operator-reported. The file sequence alone cannot establish the third reset time, OLED message or reason for starting file 04. Record the displayed outcome and reset times during a timed repeat if independent proof is needed.
