# USB installation and restart verification

**USB-DEV42 | 2026-12-17 | Pass after restart**

## Objective and setup

Install 1.2.1-dev42 on SkiDrive_1757338, hardware SKIDRIVE_T41_PROTO_A. Confirm that the same logger returns with the intended firmware and no reported storage or capture faults. The operator confirmed USB-only power, CAN disconnected and SD transfers complete.

## Procedure and evidence

1. Identify the unit on COM8 using `device_info`. The previous build was 1.2.1-dev41.
2. Request `prepare_update` and check `update_status`. Require ready before programming.
3. Check the HEX digest and the single attached USB target. Use the standalone loader and wait for restart.
4. Read both identity and update status again on COM8.

Preparation reported ready. The loader returned exit code zero.

| Check | Observed after restart |
|---|---|
| ID | SkiDrive_1757338 |
| Hardware | SKIDRIVE_T41_PROTO_A |
| Firmware | 1.2.1-dev42 |
| Protocol | 1 |
| SD mounted / OLED ready | true / true |
| Logging fault | false |
| SD failures / log drops / capture drops | 0 / 0 / 0 |
| Update state | not_prepared |

The USB replies were recorded during the installation session. HEX SHA-256 verified before programming is shown below.

`06AF403CBFC90D3878DFA1A24FC56866A53D056CF2968C6270DA4D9D0AEFD4A8`

## Scope and follow-up

This verifies USB installation and identity only. Run the eight-ECU simulation separately to verify selective retry after a partially successful scan.
