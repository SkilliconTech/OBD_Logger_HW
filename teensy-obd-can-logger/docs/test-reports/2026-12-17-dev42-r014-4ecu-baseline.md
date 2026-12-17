# R014 | 4-ECU baseline | OBD-01

17 December 2026 | Live bench captures | SkiDrive_1757338 | 1.2.1-dev42

**Pass for discovery and sustained contact.** The recorded frame order matches CANking.

## Setup and acceptance

SKIDRIVE_T41_PROTO_A, 500 kbit/s, 11-bit functional ID 7DF, RX 0, configuration A2ED5E62, 100 requests, zero round delay and a 70 ms initial timeout. Expect IDs 7E8 through 7EB, all 100 jobs supported, 121 unique request and ECU pairs, no link loss, receive drops or hardware overruns.

Compare `03_OBD_1757338.LOG` with `4ECU_TEST_2.asc`. CANking header time 16:23:38 in 24-hour notation. The logs establish a four, eight, four sequence. This run was shorter than the suggested 60 s. The case requires discovery and polling without losing the link and does not specify a minimum duration.

## Observations

- Initial 01 00 replies arrived in 2.65 to 4.61 ms on the analyzer. The filter summary appeared at 386 ms. All 4 IDs answered and all 100 jobs were supported. No base mode needed a retry.
- The first complete polling round contained 121 distinct service, identifier and ECU combinations. The logger completed 75 rounds over 40.040 seconds to closure.
- 7521 request frames include nine discovery queries and 7512 scheduled submissions. 9132 raw replies were recorded. 9092 scheduled responses were positive and none were negative.
- All 16653 records match by standard ID, DLC 8, eight data bytes and occurrence count. No CANking error frames, COMM_LOST, controller restart gaps, hardware overruns, software drops or failed writes.
- 3 scheduled transactions timed out with 4 expected replies missing at the deadline. The matching replies are present in the raw captures.

## Timing evidence

CANking times below measure request frame to matching response by service, identifier and ECU before the request repeats. SkiDrive starts timing at mailbox submission.

- 01 05 from 7E8 took 83.03 ms. 01 01 from 7E8 and 7E9 took 98.90 and 77.65 ms respectively.\n- 02 4C 00 from 7E9 took 70.66 ms.

## Limits and follow-up

Keep the 70 ms setting. Repeat with controlled response delays if investigating the timeouts. The earlier four-ECU failure was not reproduced. Its cause remains open. This normal baseline does not test selective retry. Run REC-01 separately.
