# Eight ECUs and the response deadline, run 2

**OBD-20261216-05 | 2026-12-16 | 1.2.1-dev40**

**Result.** Discovery passed. Three near-deadline replies were marked missing.

## Test objective

Check whether the near-deadline discrepancy recurs on a second dev40 run with the same 100 configured requests.

## Setup and method

SkiDrive_1757338 (SKIDRIVE_T41_PROTO_A), 500 kbit/s, 11-bit functional request ID 7DF. The initial response window was 70 ms. The configuration fingerprint was `A2ED5E62` with zero delay between rounds. The DiagRA petrol simulation supplied eight ECU responses for 100 distinct service and identifier requests.

Run the simulator, record the CAN bus in CANking and select OBD on the logger. Close recording before retrieving the log. Compare raw CAN IDs and all eight data bytes in sequence. Count the decoded transaction lines separately from the raw frames. CANking timestamps reflect bus activity. SkiDrive timestamps start at mailbox submission and use software capture for replies.

## Observed results

| Measure | Value |
|---|---:|
| Recording duration | 628.734 seconds |
| Configured / enabled / skipped | 100 / 100 / 0 |
| Supported at discovery / confirmed later | 100 / 0 |
| Final supported / unsupported / unknown | 100 / 0 / 0 |
| Distinct requests sent / total scheduled sends | 100 / 166,617 |
| Positive / negative ECU replies | 248,237 / 0 |
| Requests with timeouts / missing expected replies | 14 / 42 |
| Completed rounds | 1,666 |
| Scheduled sends per second over full recording | 265.00 |
| Approximate round time at that rate | 0.377 s |
| Longest SD write | 84.028 ms |

One request may have both successful and missing replies. The logger reported zero hardware overruns, capture drops, log drops, SD write failures and unwritten bytes at closure.

All eight ECUs responded to `01 00` within 3.93 ms. All 149 expected pairs appeared. Of 42 missing replies, CANking placed 39 beyond the deadline. The other three were `02 0D 00` from 7ED at 69.89 ms, `01 02` from 7E8 at 69.46 ms and `01 0C` from 7EC at 69.89 ms. SkiDrive displayed 70 ms for each.

## CANking comparison

Readable raw frames by hexadecimal identifier, before alignment. The totals include discovery traffic.

| CAN ID | CANking | SkiDrive |
|---|---:|---:|
| 7DF | 166,622 | 166,622 |
| 7E8 | 31,669 | 31,668 |
| 7E9 | 31,668 | 31,667 |
| 7EA | 33,334 | 33,331 |
| 7EB | 30,001 | 30,002 |
| 7EC | 30,001 | 30,001 |
| 7ED | 30,002 | 30,001 |
| 7EE | 30,003 | 30,001 |
| 7EF | 31,669 | 31,668 |
| **Total** | **414,969** | **414,961** |

414,952 frames aligned in order. Both copies contain malformed lines near 16 MiB boundaries. The remaining differences include a local ordering change. The raw count difference alone cannot establish frame loss.

## Follow-up

Use dev41 to repeat the timing check. Confirm the installed build in the file header and use controlled delays for the exact boundary.

## Evidence

CANking recorded the start as Wed Dec 16 04:56:54 pm 2026. The time zone is unspecified. SHA-256 identifies the exact files reviewed.

- `8ECU_TEST_1 (1).asc`
  `6633375c1ccbb57fc9bbf9b99b607fb75636d1c0455f5691694f65b3582b7b51`
- `01_OBD_1757338 (2).LOG`
  `08e429f93dee2aae3bdfea45c032b71e32e1bfe50a2dee92c11e2cd529d20ba2`
