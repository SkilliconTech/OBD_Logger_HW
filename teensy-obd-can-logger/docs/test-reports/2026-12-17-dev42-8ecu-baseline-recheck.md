# 8-ECU baseline recheck | 17 December 2026

**Operator-reported CAN bench observation.** Communication worked according to the operator. Responder count and polling coverage remain unverified.

## Setup and expectation

The preceding bench setup was SkiDrive 1.2.1-dev42 with DiagRA S at 500 kbit/s, standard 11-bit addressing and a 70 ms initial response window. The exact build, active project and JSON for this repeat were not independently verified.

The reference file SIM_02_Petrol_8ECU_100.log specifies request 01 00 on 7DF and replies beginning 41 00 from 7E8 through 7EF within 5 to 26 ms. These are file values, not measured bus timings.

## Interpretation and next check

This result shows communication can work on the bench. It does not validate SIM_10 selective retry. Preserve the working project as a control and compare initial 01 00 traffic after switching to the four-ECU project.

No new paired captures accompanied this observation. The prior silent SIM_10 captures were excluded. Record CANking before starting OBD and retain both logs through shutdown.
