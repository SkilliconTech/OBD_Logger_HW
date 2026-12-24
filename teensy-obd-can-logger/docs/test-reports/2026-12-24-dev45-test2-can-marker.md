# dev45-test2 quiet CAN capture

2026-12-24 | Physical USB bench, no CAN traffic | FAIL readiness check

SkiDrive_1757338 on COM8, version 1.2.1-dev45-test2, USB only, SD mounted, CAN selected. Operator confirmed NO TRAFFIC. Expected a running capture with an enabled watchdog and a valid nonzero recovery marker.

device_info and update_status reported CAN, no logging fault, no SD failures or drops. The read-only freeze_check reply was:

    BENCH FREEZE REJECTED: recovery marker missing; WCR=1734 marker=00000000 running=1 capture=1

The watchdog enable bit was set but the saved check word read zero. No freeze or restart was attempted. This confirms the blocking condition, not why the check word was zero. Inspect all retained words immediately after writing, before CAN initialization and during the loop. Verify write completion and any later cancellation before attempting a controlled reset. Keep the guard in place.
