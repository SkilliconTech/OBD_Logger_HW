# Eight-ECU ErrorTEST 5 | 17 December 2026

**CAN bench, dev42.** Sustained polling and file rotation observed. End-to-end file integrity remains unverified. This run does not prove selective retry.

## Setup and acceptance

SkiDrive_1757338, 1.2.1-dev42, 500 kbit/s, 11-bit 7DF, config A2ED5E62. Check for eight responders, discovery of 100 requests, a 70 ms response window and continuity against CANking. Inputs were the (1) copies of 08, 09 and 10 OBD logs plus 8ECU_ErrorTEST_5.asc. Segment markers and continuous elapsed timestamps establish one session. No raw files are included.

## Results

The logger closed at 8,312.203 s after user exit. It reported all 100 supported during discovery, 1,522,325 scheduled submissions, 2,267,778 positive responses, no negative responses, 217 timed-out transactions and 502 missing expected ECU replies. Multiple ECUs can be missing from one transaction. No COMM_LOST or CAN_ERROR entries were found. Final counters reported zero hardware overruns, receive drops, log drops, controller restart gaps and write failures. Longest SD write was 131.761 ms. This alone does not establish a timeout cause.

| Segment | Bytes supplied | Timeouts | Missing replies |
| --- | ---: | ---: | ---: |
| 08 | 249,984,585 | 121 | 285 |
| 09 | 249,985,076 | 85 | 189 |
| 10 | 120,351,354 | 11 | 28 |

## Independent comparison

The first 100 valid CANking frames aligned at logger time 16.469 s. Compared standard IDs and all eight bytes in order, resuming on 30 consecutive matches after discrepancies. CANking contained 3,780,691 parseable frames, including 1,518,354 requests and all eight response IDs. The shared interval contained 236 records only in the logger copy, 250 only in CANking and four swapped adjacent pairs. These differences cannot be classified as physical frame losses from these files.

For each missing reply, looked for a positive response from the expected ID with matching mode and PID before the same request repeated or 500 ms elapsed, whichever came first. 488 matches came after 70 ms on the analyzer clock. Three measured 69.800–69.810 ms, too close to settle using bus time versus mailbox submission time. Eleven were excluded near alignment gaps. This is a correlation, not proof of which transaction produced every late reply.

## File integrity and next step

All four supplied files show broken or joined records near multiples of 16 MiB plus approximately 2.5 KiB. In 08 at 224424 ms a length-eight record ends after 03 41 33. The analyzer also has a truncated row near 541.48 s. Since both independent sources show a similar pattern, verify originals and the shared transfer path before attributing damage to firmware. Compare SHA-256 and byte counts against direct SD and original CANking files. Inspect these offsets locally and repeat comparison on intact copies. Keep the 70 ms deadline unchanged.