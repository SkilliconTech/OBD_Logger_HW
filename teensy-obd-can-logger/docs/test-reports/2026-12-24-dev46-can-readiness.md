# Verify RAM2 recovery record during quiet CAN capture

2026-12-24 | Passive CAN bench readiness | PASS for readback only

USB only, CAN disconnected, operator selected CAN and reported NO TRAFFIC. Device SkiDrive_1757338 on COM8, firmware 1.2.1-dev46-test. Expected the complete saved record to match the active run, unlike the zero marker in dev45-test2.

Two freeze_check commands separated by device_info returned the same line:

    BENCH READY: freeze permitted; WCR=1734 marker=D7097AB7 resets=0 file=3 running=1 capture=1

The device reported CAN mode, SD and OLED ready, zero storage failures and zero log or capture drops. The command compared the saved mode, file number, fingerprint and reset history with the in-memory session, including its checksum. This does not identify why the old SNVS read was zero.

Readiness only. No deliberate freeze, watchdog restart, SD file continuity or three-reset cutoff was tested. Next use disposable media and stable power on an isolated bench to test two resumptions and a third reset within 300 seconds.
