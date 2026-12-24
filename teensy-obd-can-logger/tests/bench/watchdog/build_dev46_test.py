"""Build the isolated SkiDrive dev46 watchdog diagnostic bench image. No upload."""
import hashlib
import io
from pathlib import Path
import subprocess
import sys
import zipfile

PROJECT = Path(__file__).resolve().parents[3]
SKETCH = "TeensyOBDSDLogger"
TREE = "e2954caf2f6596631839c4d61bcd1dddbd3bc848"
OUT = PROJECT / "build" / "dev46-test"
CLI = Path(r"C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe")

INJECT = r'''      const bool checkOnly=!overflow && length==12 && memcmp(command,"freeze_check",12)==0;
      if(checkOnly || (!overflow && length==6 && memcmp(command,"freeze",6)==0)){
        const char *failure=nullptr;
        if(!(running))failure="recording not running";
        else if(!(canStarted))failure="CAN not started";
        else if(!(captureEnabled))failure="capture disabled";
        else if(!(configGood))failure="invalid configuration";
        else if(!(sdGood))failure="SD unavailable";
        else if(!(obdfile))failure="log file closed";
        else if(finished)failure="finished";
        else if(closing)failure="closing";
        else if(stopRequested)failure="stop requested";
        else if(loggingFault)failure="logging fault";
        else if(recoveryError)failure="recovery error";
        else if(fileTransferActive)failure="USB transfer";
        else if(sdMode)failure="SD mode";
        else if(sdAccessRequested)failure="SD handoff";
        else if(firmwareUpdateRequested)failure="firmware update";
        else if(modeSelection.active)failure="menu open";
        else if(exitConfirmation.active)failure="exit confirmation";
        else if(!(!mode4Requested))failure="Mode 04 queued";
        else if(!(!mode4Feedback.occupied()))failure="Mode 04 busy";
        else if(communicationRecovery.active())failure="controller recovering";
        else if(userButton.holding())failure="button held";
        else if(!(WDOG1_WCR & WDOG_WCR_WDE))failure="WDOG1 disabled";
        else if(!recordingGuard.verified())failure="RAM2 recovery verification failed";
        if(checkOnly || failure){
          Serial.printf("BENCH %s: %s; WCR=%04X marker=%08lX resets=%u file=%lu running=%u capture=%u\n",
            failure?"FREEZE REJECTED":"READY",failure?failure:"freeze permitted",
            unsigned(WDOG1_WCR),(unsigned long)recordingGuard.marker(),
            unsigned(recordingGuard.previous().count),(unsigned long)recordingGuard.previous().index,unsigned(running),unsigned(captureEnabled));
        }else{
          Serial.println("BENCH FREEZE: waiting for WDOG1");
          Serial.send_now();
          // No watchdog service, software reboot or interrupt masking.
          // If the hardware fails to reset, end the test with a fault.
          const uint32_t began=millis();
          while(uint32_t(millis()-began)<20000u){asm volatile("nop");}
          Serial.println("BENCH FAIL: watchdog did not reset in 20 seconds");
          loggingFault=true;
          stopRun("Bench watchdog did not reset");
        }
        length=0;overflow=false;
        return;
      }
'''

def replace_once(path, old, new):
    data = path.read_bytes().replace(b"\r\n", b"\n")
    if data.count(old.encode()) != 1:
        raise ValueError(f"Unexpected source in {path}")
    path.write_bytes(data.replace(old.encode(), new.encode()))

def build():
    # Use only the reviewed Git tree. Never edit the shipping sketch or HEX.
    dst = OUT / "src" / SKETCH
    archive = subprocess.check_output(["git", "archive", "--format=zip", TREE], cwd=PROJECT.parent)
    with zipfile.ZipFile(io.BytesIO(archive)) as z:
        if dst.exists():
            extra = {p.relative_to(dst).as_posix() for p in dst.rglob("*") if p.is_file()} - set(z.namelist())
            if extra:
                raise ValueError(f"Unexpected files in bench sketch: {extra}")
        z.extractall(dst)
    identity = dst / "ProductIdentity.h"
    replace_once(identity, '"-dev46"', '"-dev46-test"')
    replace_once(identity, '"V" SKIDRIVE_FIRMWARE_BASE_VERSION', '"DIAG46"')
    marker = "      command[length]=0;\n"
    replace_once(dst / (SKETCH + ".ino"), marker, marker + INJECT)
    output = OUT / "teensy41"
    subprocess.run([str(sys.argv[1] if len(sys.argv)>1 else CLI), "compile",
                    "--fqbn", "teensy:avr:teensy41:usb=serialmtp",
                    "--build-path", str(output), str(dst)], cwd=PROJECT, check=True)
    image = output / (SKETCH + ".ino.hex")
    print("Bench only:", image, hashlib.sha256(image.read_bytes()).hexdigest())

if __name__ == "__main__":
    build()
