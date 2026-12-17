# ErrorTEST 5 | Visual check of two source records

17 December 2026 | SkiDrive 1.2.1-dev42 | Operator screenshot review

Follow-up to the [eight-ECU endurance test](2026-12-17-dev42-eight-ecu-errortest-5.md). Compare the operator's displayed records with the incomplete temporary copies. Each raw CAN row should show eight bytes and agree with its decoded payload.

| Segment | Elapsed ms | ECU | Raw bytes shown | Result |
| --- | ---: | --- | --- | --- |
| 08 | 224424 | 7E9 | 03 41 33 64 AA AA AA AA | Complete. Decoded payload 41 33 64 matches. |
| 09 | 3803430 | 7E9 | 06 41 01 00 87 07 00 AA | Complete. Decoded payload 41 01 00 87 07 00 matches. |

Screenshots two and three show the same record. The readiness warning concerns the contents of the reply and does not indicate a truncated row.

**Result.** Both inspected records pass the visual check. The temporary copies differ from the displayed records. These two discrepancies should not be counted as proven logger capture losses.

**Limitations and next step.** The screenshots cannot establish where the copies changed or verify entire files. Check segment 10 at 6930980 ms and the CANking row immediately after 541.446569 s. Compare original and copied file sizes and SHA-256 hashes before drawing conclusions about the transfer path.
