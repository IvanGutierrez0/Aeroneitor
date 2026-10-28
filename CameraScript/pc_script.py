import subprocess
import serial

SERIAL_PORT = "/dev/tty/0"
BAUD_RATE = 921600

def main():
  ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1)

  ffmpeg_cmd = [
      "ffplay",
      "-f",
      "h264",
      "-fflags",
      "nobuffer",
      "-flags",
      "low_delay",
      "-probesize",
      "32000",
      "-i",
      "pipe:0",
  ]

  proc = subprocess.Popen(
      ffmpeg_cmd, stdin=subprocess.PIPE, stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT
  )

  try:
    while True:
      chunk = ser.read(4096)
      if chunk:
        proc.stdin.write(chunk)
        proc.stdin.flush()


if __name__ == "__main__":
  main()