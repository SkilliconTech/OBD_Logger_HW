# SkiDrive dev42 | Eight-ECU selective discovery retry

**17 December 2026 · Offline replay passed · DiagRA S bench verification pending**

## Setup

The host test compiled the dev42 Discovery.h logic and replayed the raw exchanges from [SIM_10_Dev42_8ECU_Retry.log](../../tests/bench/diagra-petrol/SIM_10_Dev42_8ECU_Retry.log). It compared scheduled requests with the existing [100-request configuration](../../tests/bench/diagra-petrol/config_obd.json). The target is 500 kbit/s, standard 11-bit CAN, tester 7DF and eight simulated petrol ECU IDs from 7E8 through 7EF.

## Expected sequence and observed replay

| Stage | Expected behavior | Observed offline |
| --- | --- | --- |
| Initial discovery | No replies to 01 00, 02 00 00 or 02 02 00 within 70 ms | All three exchanges have zero RX frames |
| Working modes | 06 00 and 09 00 each return eight valid zero support maps | Both retained, neither repeated |
| One retry pass | 01 00, 01 20, 01 40, then 02 00 00, 02 02 00, 02 20 00, 02 40 00 | Sequence matched, all eight ECUs answered each. A further retry pass was refused |
| Polling | 100 unique requests across four rounds | All classified supported. Expected ECU sets matched all 400 exchanges. Only 7EA answered 01 03 |

The file contains 412 TX frames and 668 RX frames. Scheduled polling covers 149 distinct request and responder pairs per round. Reply delays in the file range from 5 to 26 ms. The 100 ms trace spacing is synthetic and does not set logger timing.

Simulation SHA-256 `ded4f184d3fe5fcffc361997f4cbe7602532a826bcba32faaef4fb7d3023eb3e`

## Bench check

Import into a fresh DiagRA S session. Use the linked configuration at /CONFIG/config_obd.json and capture the bus independently in CANking before starting OBD. Verify the first three requests are silent for the full 70 ms each. If responses appear immediately, configure first-occurrence suppression for those three requests on all eight ECUs and restart the session. Confirm the discovery sequence above and collect both logs.

The host test supplied transaction boundaries and enabled all four mode bits to test retry selection. It did not exercise the firmware clock, physical bus, simulator import, SD writes or the full scheduler. An immediate first reply makes this bench test inconclusive.
