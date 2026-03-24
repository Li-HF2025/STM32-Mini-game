Import("env")  # type: ignore[name-defined]
from datetime import datetime
import time

try:
    import serial  # type: ignore[import-not-found]
except Exception:
    serial = None

env = globals().get("env")
if env is None:
    class _EnvStub:
        def AddPostAction(self, *_args, **_kwargs):
            return None

    env = _EnvStub()

COM_PORT = "COM7"     # 改成你的串口号
BAUD = 115200
BOOT_WAIT_S = 1.2     # 烧录后等待单片机复位进入串口接收

def after_upload(source, target, env):
    if serial is None:
        print("[rtc_sync] pyserial not found, run: pip install pyserial")
        return

    now = datetime.now()
    weekday = now.isoweekday()  # 1=Mon ... 7=Sun

    msg = (
        f"@time,{now.year},{now.month:02d},{now.day:02d},"
        f"{weekday},{now.hour:02d},{now.minute:02d},{now.second:02d}\r\n"
    )

    print("[rtc_sync] send:", msg.strip())
    time.sleep(BOOT_WAIT_S)

    try:
        with serial.Serial(COM_PORT, BAUD, timeout=1) as ser:
            ser.write(msg.encode("ascii"))
        print("[rtc_sync] done")
    except Exception as e:
        print("[rtc_sync] failed:", e)

env.AddPostAction("upload", after_upload)