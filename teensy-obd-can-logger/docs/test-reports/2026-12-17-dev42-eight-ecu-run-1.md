# Eight ECUs with normal startup on dev42

**OBD-20261217-02 | 17 December 2026 | SkiDrive 1.2.1-dev42**

**Result.** Normal discovery and polling passed. Selective retry was not exercised. Two timing discrepancies and file integrity remain open.

## Objective and setup

Verify that an eight-ECU simulation can poll all 100 selected requests. If a configured service has no valid base map after other services respond, expect one retry of that service and retention of successful maps. Check the 70,000 microsecond initial deadline against CANking.

- SkiDrive_1757338, SKIDRIVE_T41_PROTO_A, one 500 kbit/s channel, 11-bit functional ID 7DF.
- Configuration A2ED5E62, 100 requests, zero delay between rounds.
- DiagRA petrol scenario, responder IDs 7E8 through 7EF. CANking capture started at 10:45:08 am, time zone unspecified.
- Compare eight-byte raw frames by ID, data and order. Match missing replies by request, response service, identifier and ECU, including replies after the logger moved to the next request.

## Startup and polling

All eight replies to 01 00 arrived between 1.79 and 4.61 ms on CANking. The discovery sequence was 01 00, 01 20, 01 40, 02 00 00, 02 02 00, 02 20 00, 02 40 00, 06 00 and 09 00. Each base request occurred once during discovery. The logger finished discovery at 395 ms with all 100 requests enabled and none unknown. No COMM_DISCOVERY_RETRY appeared. Both traces contained all 149 expected request and ECU combinations.

| Measure | Result |
|---|---:|
| Elapsed time at closure | 1,190.060 s |
| Completed 100-request rounds | 2,549 |
| Mean / median between consecutive round completions | 466.56 / 465 ms |
| Scheduled sends / average per second | 254,975 / 214.25 |
| Positive / negative replies | 379,875 / 0 |
| Timed-out requests / missing expected replies | 19 / 50 |
| No reply / partial replies by deadline | 10 / 9 |

The previous dev41 test averaged about 6.58 seconds per round after partial discovery. Startup conditions differed, so this run cannot establish the effect of retrying a failed mode. Readable live RPM responses remained at 1,200 rpm.

## Timeout review

All 50 missing replies could be matched to frames in CANking. Of these, 48 arrived after 70 ms, up to 171.26 ms. Two arrived 110 microseconds before the cutoff on CANking.

| Request | ECU | SkiDrive TX / RX in ms | CANking interval | SkiDrive timeout check |
|---|---|---|---:|---:|
| 01 0C | 7EB | 854503 / 854573 | 69.89 ms | 70,001 us |
| 01 0D | 7EC | 1068173 / 1068243 | 69.89 ms | 70,001 us |

In both cases the raw reply appears after the next TX entry in SkiDrive. The logger measures from mailbox submission to software capture. Its timeout check is precise to microseconds, but the raw TX and RX lines show whole milliseconds. The two clocks and reference events cannot establish the exact receiver-side elapsed time. No timeout check occurred before 70,000 us.

## Recording health and evidence limits

SkiDrive reported 379,997 received and drained frames, peak queue occupancy 8 of 65,536, and zero receive drops, hardware overruns, log drops, SD write failures, unwritten bytes or controller restarts. The longest SD write took 60.232 ms. The user exited to the menu and the log closed.

| Readable raw records | CANking | SkiDrive |
|---|---:|---:|
| Requests including discovery | 254,970 | 254,971 |
| Replies | 379,981 | 379,979 |
| Total | 634,951 | 634,950 |

Sequence comparison aligned 634,918 records. The files contain malformed sections near six 16 MiB boundaries in the LOG and two in the ASC, plus ordering differences near the two deadline cases. A one-record difference in totals does not establish one lost frame. Complete agreement remains unverified.

## Next test

1. Delay the first Mode 01 and Mode 02 replies beyond 70 ms. Return Mode 06 and Mode 09 maps in time. Answer the retries promptly. Verify one COMM_DISCOVERY_RETRY for each of 01 and 02, none for 06 or 09, and 100 confirmed requests.
2. For 01 03, verify that only 7EA is expected and polling advances on its reply. Test 69,890, 69,999 and 70,000 microseconds with precise submission and receive timestamps.
3. Compare original and copied file hashes before attributing damaged lines to the logger.

## SHA-256 of the reviewed copies

- `8ECU_TEST_1 (2).asc`
  `69245cdbd6d26bf501c5f657def9bf08b587144c87f371c4717dd130c7860c55`
- `01_OBD_1757338 (3).LOG`
  `d4ca99c56be9eb94aefa740a36a4326e7990297dcb4231b84515375ee2f5ccb7`
