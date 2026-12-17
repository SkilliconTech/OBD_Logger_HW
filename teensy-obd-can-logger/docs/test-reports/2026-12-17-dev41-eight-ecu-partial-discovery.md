# Eight ECUs after partial discovery

**OBD-20261217-01 | 2026-12-17 | 1.2.1-dev41**

**Result.** Timing counts agree with CANking. Partial discovery recovery failed.

## Test objective

Check the 70 ms cutoff and whether the logger recovers when some services respond after the deadline.

## Setup and method

SkiDrive_1757338 (SKIDRIVE_T41_PROTO_A), 500 kbit/s, 11-bit functional request ID 7DF. The initial response window was 70 ms. The configuration fingerprint was `A2ED5E62` with zero delay between rounds. The DiagRA petrol simulation supplied eight ECU responses for 100 distinct service and identifier requests.

Run the simulator, record the CAN bus in CANking and select OBD on the logger. Close recording before retrieving the log. Compare raw CAN IDs and all eight data bytes in sequence. Count the decoded transaction lines separately from the raw frames. CANking timestamps reflect bus activity. SkiDrive timestamps start at mailbox submission and use software capture for replies.

## Observed results

| Measure | Value |
|---|---:|
| Recording duration | 3870.564 seconds |
| Configured / enabled / skipped | 100 / 100 / 0 |
| Supported at discovery / confirmed later | 0 / 100 |
| Final supported / unsupported / unknown | 100 / 0 / 0 |
| Distinct requests sent / total scheduled sends | 100 / 58,782 |
| Positive / negative ECU replies | 87,576 / 0 |
| Requests with timeouts / missing expected replies | 54,669 / 382,680 |
| Completed rounds | 587 |
| Scheduled sends per second over full recording | 15.19 |
| Approximate round time at that rate | 6.585 s |
| Longest SD write | 156.562 ms |

One request may have both successful and missing replies. The logger reported zero hardware overruns, capture drops, log drops, SD write failures and unwritten bytes at closure.

The first Mode 01 map took 164.44 to 183.30 ms. The Mode 02 map took 130.73 to 135.59 ms and the freeze-frame check took 76.88 to 81.32 ms. Modes 06 and 09 replied in time, so the logger counted eight ECUs and skipped empty-scan recovery.

The fixture predicted 87,594 scheduled replies. CANking showed 87,576 inside the window and 18 late across eight requests. The in-window count agrees with accepted replies. The latest in-window delay was 69.04 ms. The recording did not test 69.999 ms.

The logger expected replies from all eight ECUs for jobs with unknown maps. For example, only 7EA should answer `01 03`. It replied in 3.07 ms and the logger still waited for the other seven. This inflated the missing-reply counter. It does not represent 382,680 dropped frames.

## CANking comparison

Readable raw frames by hexadecimal identifier, before alignment. The totals include discovery traffic.

| CAN ID | CANking | SkiDrive |
|---|---:|---:|
| 7DF | 58,787 | 58,787 |
| 7E8 | 11,175 | 11,175 |
| 7E9 | 11,175 | 11,175 |
| 7EA | 11,762 | 11,761 |
| 7EB | 10,586 | 10,585 |
| 7EC | 10,587 | 10,587 |
| 7ED | 10,587 | 10,587 |
| 7EE | 10,587 | 10,587 |
| 7EF | 11,175 | 11,175 |
| **Total** | **146,421** | **146,419** |

All 58,787 transmitted frames matched. Two responses were unreadable near 16 and 32 MiB in the log copy. The other 146,419 frames matched by ID and bytes in order. The runtime count of 87,634 received frames equals CANking.

## Follow-up

Repeat on dev42 with 01 and 02 delayed and 06 and 09 on time. Check for one `COMM_DISCOVERY_RETRY` per failed configured mode, retained successful maps and early completion for `01 03`.

## Evidence

CANking recorded the start as Thu Dec 17 09:13:42 am 2026. The time zone is unspecified. SHA-256 identifies the exact files reviewed.

- `8ECU_TEST_2 (1).asc`
  `0c30d2639ed892930869ab027dab590d214c56210e2b2316d646c11ce5784d16`
- `02_OBD_1757338 (1).LOG`
  `9298da272e7086bc6e919259acd7fd6cc98ddfde619c1f18e5d8b1a248609d33`
