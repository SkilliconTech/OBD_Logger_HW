# SkiDrive OBD/CAN logger

The [combined firmware](teensy-obd-can-logger/README.md) runs on one Teensy 4.1 CAN channel.
Choose active OBD polling, passive Classical CAN recording or USB access to the SD card.

- [Firmware sketch](teensy-obd-can-logger/TeensyOBDSDLogger/TeensyOBDSDLogger.ino)
- [Configuration guide](teensy-obd-can-logger/config-generator.md)
- [Software flowchart](teensy-obd-can-logger/docs/flowcharts/OBD-CAN_Software-Flowchart.pdf)
- [Test reports](teensy-obd-can-logger/docs/test-reports)
- [Build and regression checks](teensy-obd-can-logger/test.ps1)

Check [ProductIdentity.h](teensy-obd-can-logger/TeensyOBDSDLogger/ProductIdentity.h) for the firmware version in this checkout.
Dated reports and flowcharts describe the builds they were prepared for.
