# dev45-test2 diagnostic build

2026-12-24 | Automated compile | PASS

Windows, Python, Arduino CLI, Teensy 4.1 core 1.62.0, Serial + MTP. Ran tests/bench/watchdog/build_dev45_test.py against the pinned dev45 sketch tree. Expected an isolated DIAG45 image providing a read-only freeze_check and specific guard messages, leaving the standard firmware unchanged.

Compilation succeeded. RAM1 free for locals 92,544 bytes. RAM2 free 461,088 bytes. The installed FlexCAN_T4.tpp emitted the line 1363 strncpy warning. HEX SHA-256 00c74d224218c851bc19e681f69d51105777cf07bc95f89dbe5ab0b83d44b48a.

This verifies the build only. Verify USB after flashing, then check recording and the retained marker separately without forcing a hang.
