# Empty startup scan recovery

**REG-DEV40 | 2026-12-16 | 1.2.1-dev40 | Automated tests passed**

## Objective

Recover expected responders after a silent first scan without repeated discovery loops.

## Test method

Simulate a first discovery pass with no responding ECU. Then supply valid contact and simulate eight responders advertising RPM. Run a normal scan and an additional silent scan as controls.

## Result

The test armed one recovery after an empty inventory. The first positive reply triggered the retry. The next seven did not trigger another scan. The rescanned list supplied eight expected RPM responders. A normal first scan did not arm recovery and a second empty scan did not create an endless retry.

The project test run and Teensy 4.1 Serial + MTP compilation succeeded. The compiler flagged possible string truncation in the FlexCAN_T4 error reporting code. This warning was outside the behavior exercised by the test.

## Evidence and limits

The test session used `test.ps1` and `tests/test_discovery.cpp` from the combined logger project at the corresponding build. The build reference in Anurag's repository is `43dc9ad`.

A real run must start with every service silent. If Modes 06 and 09 respond, the inventory is not empty. That separate case is covered by the dev42 partial recovery test.
