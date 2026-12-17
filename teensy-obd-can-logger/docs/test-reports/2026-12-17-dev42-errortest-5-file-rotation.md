# ErrorTEST 5 | File rotation continuity

17 December 2026 | SkiDrive 1.2.1-dev42 | Offline comparison of an eight-ECU bench recording

## Setup and expected result

Compare the (1) copies of SkiDrive_1757338 segments 08, 09 and 10 against 8ECU_ErrorTEST_5 (1).asc from CANking. The logger used 500 kbit/s, 11-bit addressing and 100 configured requests. Each rotation should preserve every raw request and reply in order even if one exchange spans two files.

## Evidence

For each rotation, join the last 1,000 raw CAN frames of the closing file with the first 1,000 of the next. Match standard ID and all eight bytes in order against contiguous CANking data frames near the corresponding time. Each 2,000-frame sequence matched once in its search window and contained 801 requests and 1,199 replies.

| Transition | Last and next logger times (ms) | Adjacent CANking times (s) | ECU replies before + after |
| --- | --- | --- | --- |
| 08 to 09 | 3563535 to 3563536 | 3547.052030 to 3547.052630 | 6 + 2 for 02 0C 00 |
| 09 to 10 | 6776097 to 6776098 | 6759.579729 to 6759.580410 | 3 + 5 for 01 01 |

Both exchanges included all IDs from 7E8 to 7EF exactly once. The measured intervals of 600 and 681 microseconds are between adjacent bus frames, not measurements of file-close duration.

## Result and limits

Both rotations passed. No missing, extra or reordered frames were found in the 4,000 compared records. A reader must follow the next segment to see the complete exchange. This check does not establish whole-run integrity or address copy discrepancies elsewhere. Repeat under higher bus load and with slower SD cards before generalizing the result.
