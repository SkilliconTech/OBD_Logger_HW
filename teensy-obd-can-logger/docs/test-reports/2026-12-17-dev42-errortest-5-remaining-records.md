# ErrorTEST 5 | Segment 10 and CANking visual verification

17 December 2026 | SkiDrive 1.2.1-dev42 | Eight-ECU bench recording | Operator screenshot review

## Expected and observed

Check the two remaining locations from the [first visual check](2026-12-17-dev42-errortest-5-visual-check.md). Both should show complete eight-byte records with IDs and timestamps. These are separate exchanges on different capture clocks.

| Source | Request on 7DF | Response | Observed bytes |
| --- | --- | --- | --- |
| SkiDrive segment 10 | 02 0C 00 at 6930973 ms | 7ED at 6930980 ms | 05 42 0C 00 19 00 AA AA |
| CANking ErrorTEST 5 | 02 4D 00 at 541.446569 s | 7EA at 541.450070 s | 05 42 4D 00 00 05 AA AA |

The first response matches the displayed decoded payload. The second immediately follows the selected request and precedes the next request at 541.450410 s. Both replies match their requested PID and freeze frame 00.

## Result and limits

Both checks passed. All four selected locations show complete records in the operator's views despite broken rows in the temporary copies. These four discrepancies provide no evidence of logger frame loss. Full-run integrity and the point where the files changed remain unresolved.

Compare byte counts and SHA-256 hashes of each original against its own copy at each transfer step. Repeat the [endurance comparison](2026-12-17-dev42-eight-ecu-errortest-5.md) using verified copies before assigning a frame-loss count. No firmware change follows from this visual check.
