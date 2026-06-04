#!/usr/bin/env python3
"""Send a railcal command (or just listen) over USB-CDC and print output.

Usage:
  railcal_send.py                  # just listen ~2s
  railcal_send.py l90              # send "l90", then listen
  railcal_send.py --reset          # pulse RTS to reboot, capture boot banner
  railcal_send.py --delay 0.8 ...  # hold each step this long (slow sweep)
"""
import sys, time, serial

PORT = "/dev/ttyACM0"
BAUD = 115200

def main():
    args = sys.argv[1:]
    do_reset = "--reset" in args
    delay = 0.15
    if "--delay" in args:
        i = args.index("--delay")
        delay = float(args[i + 1])
        del args[i:i + 2]
    cmds = [a for a in args if not a.startswith("--")]

    ser = serial.Serial()
    ser.port = PORT
    ser.baudrate = BAUD
    ser.dtr = True   # assert DTR so CDC enumerates / accepts input
    ser.rts = False
    ser.timeout = 0.2
    ser.open()

    if do_reset:
        ser.dtr = False
        ser.rts = True
        time.sleep(0.1)
        ser.rts = False
        time.sleep(0.4)

    def drain(seconds):
        end = time.time() + seconds
        while time.time() < end:
            line = ser.readline()
            if line:
                sys.stdout.write(line.decode(errors="replace"))
                sys.stdout.flush()

    time.sleep(0.2)
    drain(0.3)
    for c in cmds:
        ser.write((c + "\n").encode())
        ser.flush()
        drain(delay)        # hold this step before the next, printing its echo

    drain(2.0)
    ser.close()

if __name__ == "__main__":
    main()
