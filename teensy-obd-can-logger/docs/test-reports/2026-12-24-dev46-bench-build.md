# Record isolated dev46-test compilation

2026-12-24 | Isolated diagnostic build | PASS

Windows, Python, Arduino CLI, Teensy 4.1 serialmtp. Expected tests/bench/watchdog/build_dev46_test.py to build a separate diagnostic image from sketch tree e2954caf2f6596631839c4d61bcd1dddbd3bc848 without inserting freeze in the normal sketch.

Build completed, ARM RAM1 free 92544 and RAM2 free 461056 bytes. FlexCAN_T4.tpp line 1363 produced its existing warning. Diagnostic HEX SHA-256 5279722065e44fde9697470acdd0fc37ca19c5620ddf7716d7b6c6da5d20ea23.

The build alone does not prove USB behavior or physical recovery. Check the version, idle rejection and active readiness separately.
