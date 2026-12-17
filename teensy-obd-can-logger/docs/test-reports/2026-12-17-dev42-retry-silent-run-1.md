# Eight-ECU selective retry bench test | Logger run 01

**17 December 2026 · SkiDrive 1.2.1-dev42 · CAN bench · Selective retry unverified**

## Setup and expected behavior

SkiDrive_1757338, 500 kbit/s, 11-bit functional request ID 7DF, configuration A2ED5E62, 100 entries. The SIM_10 scenario requires silence on the first 01 00, 02 00 00 and 02 02 00, followed by replies from 7E8 through 7EF on 06 00 and 09 00. This should allow one retry of the missing modes. Actual simulator import settings are unverified.

## Evidence

Logger file `01_OBD_1757338 (4).LOG` and CANking `8ECU_TEST_3.asc`. All 90 CANking frames were 7DF requests. CAN ID, length and all eight bytes matched the first 90 logger submissions in order. After aligning first transmissions, the largest timing difference was 0.98 ms. The last observed request was at 17.4685 s relative to the first. Four later logger submissions cannot be verified on the wire. No ECU responses appeared in the capture.

The logger recorded 94 submissions, 94 no-response timeouts with a 70,000 microsecond initial window, and zero received frames. This includes five discovery requests, 71 scheduled requests and 18 connection probes. All 100 entries remained unknown. None were confirmed unsupported. The logger entered COMM_DISCOVERY_WAIT at 352 ms and COMM_LOST at 5469 ms. CAN errors appeared at 19469 ms, after communication loss. TXerr reached 128 and the logger reported 3 controller restart gaps. Receive drops, log drops and hardware overruns were zero.

## Conclusion and next action

The required Mode 06 and 09 replies were absent. With no discovered ECU, the logger waited for first contact. Repeated 01 00 probes do not demonstrate selective retry. The later transmission errors do not explain the initial silence.

Repeat the known working SIM_02 eight-ECU baseline on the same setup. If it works, check the SIM_10 import and response rules for 06 00 and 09 00. If it also fails, verify simulator channel, bitrate and bus connections. Start CANking before OBD and stop it after log closure. Keep the 70 ms setting.
