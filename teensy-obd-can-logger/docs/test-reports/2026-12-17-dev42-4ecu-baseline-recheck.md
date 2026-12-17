# 4-ECU baseline recheck | 17 December 2026

**Operator-reported CAN bench observation.** The operator saw LINK LOST. Communication did not remain healthy. Cause undetermined.

## Setup and expectation

The preceding bench setup was SkiDrive 1.2.1-dev42 with DiagRA S at 500 kbit/s, standard 11-bit addressing and a 70 ms initial response window. The exact build, active project and JSON for this repeat were not independently verified.

The reference file SIM_02_Petrol_4ECU_100.log specifies request 01 00 on 7DF and replies beginning 41 00 from 7E8 through 7EB within 5 to 14 ms. These are file values, not measured bus timings.

## Interpretation and next check

The display can indicate missed probes, a lost connection or CAN recovery. The firmware resets the missed probe counter on a recognized response from one ECU. Check for initial and later replies in CANking and compare against the device log around the first loss.

No new paired captures accompanied this observation. The prior silent SIM_10 captures were excluded. Record CANking before starting OBD and retain both logs through shutdown.
