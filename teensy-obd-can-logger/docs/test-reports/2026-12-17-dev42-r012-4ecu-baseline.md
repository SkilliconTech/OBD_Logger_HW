# R012 | 4-ECU baseline | OBD-01

17 December 2026 | Live bench captures | SkiDrive_1757338 | 1.2.1-dev42

**Pass for discovery and sustained contact.** The order of two adjacent records needs a separate timing review.

## Setup and acceptance

SKIDRIVE_T41_PROTO_A, 500 kbit/s, 11-bit functional ID 7DF, RX 0, configuration A2ED5E62, 100 requests, zero round delay and a 70 ms initial timeout. Expect IDs 7E8 through 7EB, all 100 jobs supported, 121 unique request and ECU pairs, no link loss, receive drops or hardware overruns.

Compare `01_OBD_1757338 (5).LOG` with `4ECU_TEST_1 (1).asc`. CANking header time 16:20:28 in 24-hour notation. The logs establish a four, eight, four sequence. This run was shorter than the suggested 60 s. The case requires discovery and polling without losing the link and does not specify a minimum duration.

## Observations

- Initial 01 00 replies arrived in 2.13 to 4.18 ms on the analyzer. The filter summary appeared at 392 ms. All 4 IDs answered and all 100 jobs were supported. No base mode needed a retry.
- The first complete polling round contained 121 distinct service, identifier and ECU combinations. The logger completed 67 rounds over 42.297 seconds to closure.
- 6791 request frames include nine discovery queries and 6782 scheduled submissions. 8246 raw replies were recorded. 8207 scheduled responses were positive and none were negative.
- All 15037 records match by standard ID, DLC 8, eight data bytes and occurrence count. No CANking error frames, COMM_LOST, controller restart gaps, hardware overruns, software drops or failed writes.
- 3 scheduled transactions timed out with 3 expected replies missing at the deadline. The matching replies are present in the raw captures.

## Timing evidence

CANking times below measure request frame to matching response by service, identifier and ECU before the request repeats. SkiDrive starts timing at mailbox submission.

- 02 33 00 from 7EA took 114.95 ms. 02 0B 00 from 7E8 took 137.90 ms.\n- 02 0C 00 from 7EA took 69.97 ms on the bus. CANking saw this reply at 49.835770 s, then 02 0D 00 at 49.836030 s. The logger lists the submission before that reply, both at 36676 ms. The two timestamps refer to different processing stages.

## Limits and follow-up

Repeat near the deadline with microsecond submission and receive timestamps. The analyzer interval alone cannot prove the logger misclassified the reply. The earlier four-ECU failure was not reproduced. Its cause remains open. This normal baseline does not test selective retry. Run REC-01 separately.
