# R013 | 8-ECU baseline | OBD-02

17 December 2026 | Live bench captures | SkiDrive_1757338 | 1.2.1-dev42

**Pass for discovery and sustained contact.** The recorded frame order matches CANking.

## Setup and acceptance

SKIDRIVE_T41_PROTO_A, 500 kbit/s, 11-bit functional ID 7DF, RX 0, configuration A2ED5E62, 100 requests, zero round delay and a 70 ms initial timeout. Expect IDs 7E8 through 7EF, all 100 jobs supported, 149 unique request and ECU pairs, no link loss, receive drops or hardware overruns.

Compare `02_OBD_1757338 (3).LOG` with `8ECU_TEST_1 (3).asc`. CANking header time 16:22:02 in 24-hour notation. The logs establish a four, eight, four sequence.

## Observations

- Initial 01 00 replies arrived in 3.16 to 9.13 ms on the analyzer. The filter summary appeared at 404 ms. All 8 IDs answered and all 100 jobs were supported. No base mode needed a retry.
- The first complete polling round contained 149 distinct service, identifier and ECU combinations. The logger completed 74 rounds over 40.681 seconds to closure.
- 7504 request frames include nine discovery queries and 7495 scheduled submissions. 11242 raw replies were recorded. 11161 scheduled responses were positive and none were negative.
- All 18746 records match by standard ID, DLC 8, eight data bytes and occurrence count. No CANking error frames, COMM_LOST, controller restart gaps, hardware overruns, software drops or failed writes.
- 2 scheduled transactions timed out with 9 expected replies missing at the deadline. The matching replies are present in the raw captures.

## Timing evidence

CANking times below measure request frame to matching response by service, identifier and ECU before the request repeats. SkiDrive starts timing at mailbox submission.

- 01 02 received all eight replies after 91.56 to 95.91 ms.\n- 02 07 00 from 7E8 took 92.84 ms.

## Limits and follow-up

Keep the 70 ms setting. Repeat with controlled response delays if investigating the timeouts. The earlier four-ECU failure was not reproduced. Its cause remains open. This normal baseline does not test selective retry. Run REC-01 separately.
