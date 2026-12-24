# SIM 02 | Petrol multi-ECU baseline

These synthetic, single-frame bench traces follow the supplied DiagRA D text layout. The header identifies the target format. No actual vehicle capture or vendor validation is implied. Run generate.py to rebuild both traces and the shared SkiDrive JSON.

1. Use an isolated simulator bench. Import only SIM_02_Petrol_4ECU_100.log into a fresh DiagRA S project. Check for 7E8 through 7EB. Use a separate project for the eight-ECU file (7E8 through 7EF).
2. Set 500 kbit/s and standard 11-bit CAN. Use a passive CANking capture. With SkiDrive in the menu, check for unsolicited diagnostic replies. Start OBD with the supplied /CONFIG/config_obd.json after backing up the existing configuration.
3. Check 7DF request 01 00 and responses 41 00 from every ECU. The files specify 5 ms to 14 ms or 26 ms delays. Measure actual timing in CANking. The logger keeps its 70 ms initial window.
4. Look for 01 0C replies starting 41 0C with bytes 0C 80, 19 00, 25 80 and 12 C0 (800, 1600, 2400 and 1200 RPM). If the simulator selects only one value, inspect its response sequence settings before interpreting the run. The file cannot guarantee playback behavior.
5. Stop normally and check the final log. With all maps loaded, expect 100 configured, 100 supported during discovery, zero unknown and zero newly confirmed. Check the raw replies for multiple ECU IDs. This baseline deliberately does not exercise unknown-to-supported transitions.

The 100 distinct scheduled entries comprise 51 live and 49 freeze-frame requests. Mode 02 frame 00 holds one stored P0301 snapshot. Each file includes nine discovery exchanges (02 02 00 also appears in polling), then four rounds of 100. Expect 409 raw tester frames and 520 or 668 ECU frames in the source trace. Importers may consolidate repeats. These are test vectors, not a certified vehicle profile.

## Separate scenarios planned after import verification

SIM 01 single ECU, SIM 03 incomplete maps and unknown PID confirmations, SIM 04 late replies and silence, SIM 05 multi-frame responses, SIM 06 changing freeze-frame availability, SIM 07 negative and malformed responses, SIM 08 maximum capacity and SIM 09 extended addressing. Keep deliberately invalid traces separate from both baselines. Diesel and hybrid profiles follow petrol validation.
