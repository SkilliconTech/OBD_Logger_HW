"""Build the isolated SkiDrive dev45 watchdog bench image. No upload."""
import hashlib
import io
from pathlib import Path
import subprocess
import sys
import zipfile

PROJECT = Path(__file__).resolve().parents[3]
SKETCH = "TeensyOBDSDLogger"
TREE = "80dab75bbf0b719c4a39a705534eabfd22dbafbf"
OUT = PROJECT / "build" / "dev45-test"
CLI = Path(r"C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe")

INJECT = r'''      if(!overflow && length==6 && memcmp(command,"freeze",6)==0){
        // Do not persist the trigger. Only a fresh command can stall another run.
        if(running && canStarted && captureEnabled && configGood && sdGood && obdfile &&
           !finished && !closing && !stopRequested && !loggingFault && !recoveryError &&
           !fileTransferActive && !sdMode && !sdAccessRequested && !firmwareUpdateRequested &&
           !modeSelection.active && !exitConfirmation.active && !mode4Requested &&
           !mode4Feedback.occupied() && !communicationRecovery.active() &&
           !userButton.holding() && (WDOG1_WCR & WDOG_WCR_WDE) && SNVS_LPGPR3!=0){
          Serial.println("BENCH FREEZE: waiting for WDOG1");
          Serial.send_now();
          // No watchdog service, software reboot or interrupt masking.
          // If the hardware fails to reset, end the test with a fault.
          const uint32_t began=millis();
          while(uint32_t(millis()-began)<20000u){asm volatile("nop");}
          Serial.println("BENCH FAIL: watchdog did not reset in 20 seconds");
          loggingFault=true;
          stopRun("Bench watchdog did not reset");
        }else Serial.println("BENCH FREEZE REJECTED: active recording required");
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
    replace_once(identity, '"-dev45"', '"-dev45-test"')
    replace_once(identity, '"V" SKIDRIVE_FIRMWARE_BASE_VERSION', '"TEST45"')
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
