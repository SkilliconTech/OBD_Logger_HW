# Microsecond response deadline

**REG-DEV41 | 2026-12-16 | 1.2.1-dev41 | Automated tests passed**

## Objective

Keep the initial window at 70 ms from successful submission and base acceptance on capture time.

## Test method

Use the sequential polling test with simulated mailbox submission 900 microseconds after request preparation. Inject a pre-submission reply and replay the four delay values from dev40. Process queued replies at 81 ms. Repeat across the 32-bit microsecond counter rollover.

## Result

The pre-submission frame was ignored. Replies at 69,030, 69,200, 69,540, 69,970 and 69,999 microseconds were accepted. The test rejected arrivals at 70,000 and 70,001 microseconds. With one of two ECUs silent the request remained active at 69,999 and reported the missing responder at 70,000.

The project test run and Teensy 4.1 Serial + MTP compilation succeeded. The compiler flagged possible string truncation in the FlexCAN_T4 error reporting code. This warning was outside the behavior exercised by the test.

## Evidence and limits

The test session used `test.ps1` and `tests/test_sequential_polling.cpp` from the combined logger project at the corresponding build. The build reference in Anurag's repository is `fb04621`.

The replay uses synthetic frames and the measured delays. It does not reproduce interrupt latency or bus arbitration. Verify the cutoff independently on the bench.
