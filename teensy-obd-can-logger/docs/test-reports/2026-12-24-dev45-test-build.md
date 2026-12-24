# SkiDrive dev45-test | Isolated build check

2026-12-24 · Automated build and source comparison · PASS after correcting export path

## Setup and expectation

Windows, Python 3.12, Arduino CLI, Teensy 4.1 core 1.62.0, serialmtp. Build a bench-only copy from dev45 Git tree 80dab75bbf0b719c4a39a705534eabfd22dbafbf with tests/bench/watchdog/build_dev45_test.py. Preserve the normal sketch and standard HEX.

## Observations

The first setup attempt exported the tree from a subdirectory, so ProductIdentity.h was absent and compilation did not begin. Running the export from the repository root and normalizing the two edited files' line endings fixed staging. Source comparison showed only ProductIdentity.h (test version and TEST45 badge) and TeensyOBDSDLogger.ino (the serial command). The tracked firmware was unchanged.

The Teensy build completed with 93,568 bytes free for RAM1 locals and 461,088 bytes free on RAM2. Existing FlexCAN_T4.tpp line 1363 strncpy warning observed. Bench HEX SHA-256:

`10ae5bc98e4756efb82b733a83cc03c00d3423225830bf3f04e88aa41b0976be`

## Limits and next action

Compilation does not prove reset behavior. Check device identity and idle rejection separately, then exercise a controlled hang with test media on an isolated bench. Never distribute this image as a customer update.
