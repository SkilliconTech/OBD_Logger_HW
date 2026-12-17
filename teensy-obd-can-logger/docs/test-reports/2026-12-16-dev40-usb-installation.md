# USB installation and restart verification

**USB-DEV40 | 2026-12-16 | Pass after restart**

## Objective and setup

Install 1.2.1-dev40 on SkiDrive_1757338, hardware SKIDRIVE_T41_PROTO_A. Confirm that the same logger returns with the intended firmware and no reported storage or capture faults. The operator confirmed USB-only power, CAN disconnected and SD transfers complete.

## Procedure and evidence

1. Identify the unit on COM8 using `device_info`. The previous build was 1.2.1-dev39.
2. Request `prepare_update` and check `update_status`. Require ready before programming.
3. Check the HEX digest and the single attached USB target. Use the standalone loader and wait for restart.
4. Read both identity and update status again on COM8.

The first preparation reported failed and the OLED was offline. After a USB power cycle the OLED responded and preparation reported ready. An initial command syntax error stopped the loader command before programming. The corrected command completed successfully.The loader returned exit code zero.

| Check | Observed after restart |
|---|---|
| ID | SkiDrive_1757338 |
| Hardware | SKIDRIVE_T41_PROTO_A |
| Firmware | 1.2.1-dev40 |
| Protocol | 1 |
| SD mounted / OLED ready | true / true |
| Logging fault | false |
| SD failures / log drops / capture drops | 0 / 0 / 0 |
| Update state | not_prepared |

The USB replies were recorded during the installation session. HEX SHA-256 verified before programming is shown below.

`16B9FD24C672AB5B2592F3813244DE26B7EFDB8A56EBD8F31F15A27DCC731B9E`

## Scope and follow-up

This verifies USB installation and identity only. Run the eight-ECU simulation separately to verify recovery from an empty first scan.
