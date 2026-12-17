# Eight ECUs and the response deadline, run 1

**OBD-20261216-04 | 2026-12-16 | 1.2.1-dev40**

**Result.** Discovery passed. Four timing discrepancies require investigation. Empty-scan recovery was not exercised.

## Test objective

Verify normal discovery and compare replies reported missing with the 70 ms window in CANking.

## Setup and method

SkiDrive_1757338 (SKIDRIVE_T41_PROTO_A), 500 kbit/s, 11-bit functional request ID 7DF. The initial response window was 70 ms. The configuration fingerprint was `A2ED5E62` with zero delay between rounds. The DiagRA petrol simulation supplied eight ECU responses for 100 distinct service and identifier requests.

Run the simulator, record the CAN bus in CANking and select OBD on the logger. Close recording before retrieving the log. Compare raw CAN IDs and all eight data bytes in sequence. Count the decoded transaction lines separately from the raw frames. CANking timestamps reflect bus activity. SkiDrive timestamps start at mailbox submission and use software capture for replies.

## Observed results

| Measure | Value |
|---|---:|
| Recording duration | 1610.447 seconds |
| Configured / enabled / skipped | 100 / 100 / 0 |
| Supported at discovery / confirmed later | 100 / 0 |
| Final supported / unsupported / unknown | 100 / 0 / 0 |
| Distinct requests sent / total scheduled sends | 100 / 298,897 |
| Positive / negative ECU replies | 445,190 / 0 |
| Requests with timeouts / missing expected replies | 75 / 168 |
| Completed rounds | 2,988 |
| Scheduled sends per second over full recording | 185.60 |
| Approximate round time at that rate | 0.539 s |
| Longest SD write | 19.798 ms |

One request may have both successful and missing replies. The logger reported zero hardware overruns, capture drops, log drops, SD write failures and unwritten bytes at closure.

All eight ECUs replied to `01 00` within 9.04 ms. All 149 expected pairs appeared. Of 168 replies flagged missing, CANking placed 164 at or after the cutoff. Four arrived earlier on its clock.

| Request | ECU | CANking delay |
|---|---|---:|
| `02 47 00` | 7EC | 69.20 ms |
| `01 47` | 7EB | 69.54 ms |
| `02 08 00` | 7E9 | 69.97 ms |
| `01 0D` | 7EB | 69.03 ms |

## CANking comparison

Readable raw frames by hexadecimal identifier, before alignment. The totals include discovery traffic.

| CAN ID | CANking | SkiDrive |
|---|---:|---:|
| 7DF | 301,346 | 298,894 |
| 7E8 | 57,266 | 56,796 |
| 7E9 | 57,264 | 56,795 |
| 7EA | 60,278 | 59,784 |
| 7EB | 54,249 | 53,808 |
| 7EC | 54,251 | 53,808 |
| 7ED | 54,249 | 53,807 |
| 7EE | 54,249 | 53,808 |
| 7EF | 57,265 | 56,795 |
| **Total** | **750,417** | **744,295** |

CANking started before the logger. Exclude its first 6,119 frames to align at the first matching `01 00`. Both copies have malformed sections near 16 MiB boundaries. There were also ordering differences near the deadline. Full equivalence is unverified.

## Follow-up

Repeat with a shared microsecond clock for submission and receive capture. Include delayed processing and boundary cases at 69,999 and 70,000 microseconds.

## Evidence

CANking recorded the start as Wed Dec 16 03:38:42 pm 2026. The time zone is unspecified. SHA-256 identifies the exact files reviewed.

- `8ECU_TEST_2.asc`
  `1fe09efb2869e5df076a5a389b9d104ab5d40ab17d0e458d7ac16746cdf2d5db`
- `02_OBD_1757338.LOG`
  `06c2be49ddd9d64a7ce8e45596db68084dadd635c57b442ee2be86b6caef56b5`
