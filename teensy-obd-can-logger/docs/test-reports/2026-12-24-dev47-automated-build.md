# SkiDrive 1.2.1-dev47 automated verification

2026-12-24 | Automated regression suite and build | PASS

## Setup and acceptance

Windows, test.ps1, g++ C++11 and Arduino CLI, Teensy 4.1 core 1.62.0 with Serial + MTP. Source commits 70c7a71 and 055b1dd. Expect all 30 host programs to pass and the production sketch to compile.

## Evidence

The suite completed successfully. The new checks exercise a 500 ms OBD default, timer rollover and due times at 1, 3, 5, 65 and 125 seconds. Two initial responders were followed by an unchanged check and six additional responders. The full-window probe supplied no early completion targets. The test preserved the original job's nine submissions, appended the newly supported job once and re-enabled a manual job. Existing 70 ms response and reset policy checks passed.

The build reported 93,536 bytes free for RAM1 locals and 461,056 bytes free for RAM2 allocations. FlexCAN_T4.tpp line 1363 still warns about strncpy truncation. HEX SHA-256 is 180F95641B087C24046529B75D4698012313301FC63E1920CADCB2C992AB39D9.

## Limits and next action

No USB installation or physical CAN run. The tests exercise components and do not time hardware resets. On an isolated bench, measure the 3 s recording and 6 s initialization watchdog limits, check a cold start versus resumed startup with the same 500 ms configuration, then introduce six late responders after two seconds. Verify ECU_CHECK, ECU_REFRESH_DONE and subsequent PID replies in one log. Repeat under sustained CAN load with a slow SD card to check for unintended resets.
