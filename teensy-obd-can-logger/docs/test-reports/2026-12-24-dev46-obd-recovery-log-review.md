# OBD watchdog recovery evidence review

2026-12-24 | Offline review of OBD bench logs | PASS for file separation and resumed polling in 06 to 07

## Setup and acceptance

Seven local copies identified by their embedded /OBD_LOG/01_OBD_1757338.LOG through 07_OBD_1757338.LOG paths. All identify SkiDrive_1757338, firmware 1.2.1-dev46-test, configuration A2ED5E62 and 100 configured requests. Expect a readable interrupted file, a different file pointing to it and fresh OBD exchanges after restart. This review covers the supplied run evidence, not a new fault injection.

## Observations

All seven files contain readable text and end on a line boundary. No malformed raw CAN rows were found in the saved text.

| File | Previous file per watchdog marker | Resets in 300 s | Saved evidence |
| --- | --- | --- | --- |
| 01 | None | — | Header only |
| 02 | 01 | 1 | Header and reset marker |
| 03 | 02 | 2 | Header and reset marker |
| 04 | None | — | Header only |
| 05 | 04 | 1 | Header and reset marker |
| 06 | 05 | 2 | 6,211 TX and 9,321 RX CAN rows, interrupted without final summary |
| 07 | 06 | 2 | 1,261 TX and 1,947 RX CAN rows, closed normally at 7,000 ms |

Both 06 and 07 discovered 7E8 through 7EF. File 07 sent 01 00 at 0 ms, received the first positive reply at 2 ms and detected all eight by 8 ms. Scheduled polling submitted all 100 distinct requests, 1,252 submissions and 1,875 positive responses. No scheduled timeouts or missing replies. All 1,947 captured frames drained. Zero hardware overruns, RX drops, log drops, SD write failures or unwritten bytes. The 544 console drops are separate from file output.

## Timing exceptions in file 06

- Lines 1234–1242. Request 02 09 00 at 898 ms timed out at 968 ms. The matching 7EA response arrived at 1,018 ms, 120 ms after submission and outside the 70 ms window.
- Lines 70019–70024. Request 01 02 at 31,242 ms had replies from 7EA, 7ED and 7E9. At 31,312 ms the logger reported 7EF, 7EB, 7EE, 7E8 and 7EC missing. The saved text ends there. This does not establish what caused the reset.

## Limits and next action

No traffic was saved in 01–05. The logs cannot show whether those runs had traffic before the interruption. File 06 is readable but buffered data may have been lost. The timers restart per file. Counts 1, 2, 2 in 05–07 can occur when the oldest reset leaves the rolling window. Without external timestamps the cutoff cannot be verified. Repeat with a continuous independent CAN trace and timed reset notes to measure any gap and check the five-minute boundary. Keep the 70 ms timeout unchanged.
