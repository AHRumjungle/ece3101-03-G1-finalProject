# Ultrasonic Radar PC Display - LIVE Arduino Edition

**This is the live-only handoff package for the teammate who has the physical Arduino radar.** It does not generate fake targets, demo objects, or an animated sweep when the Arduino is disconnected. All displayed angles and red object markers originate from Arduino serial readings.

## A. Set up on Windows (VS Code)

1. Connect the Arduino with a **USB data cable** (not a charge-only cable).
2. Download/extract this folder or clone it from GitHub.
3. Open the folder in **VS Code > File > Open Folder**.
4. Open **Terminal > New Terminal** (PowerShell), and run these commands one at a time:

```powershell
python --version
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
```

The project uses Python 3.13, Pygame, and PySerial. To select your VS Code interpreter, press `Ctrl+Shift+P`, choose **Python: Select Interpreter**, and pick `.venv\Scripts\python.exe`.

## B. Check the Arduino serial output before opening the radar

The existing Arduino firmware must control the servo and sensor **and send one line per measurement**:

```text
angle_degrees,distance_centimeters
```

Example valid lines:

```text
0,-1
30,40
75,65.5
90,-1
140,25
180,-1
```

- **Angle:** 0 through 180 degrees. Screen mapping: 0 = right, 90 = top, 180 = left.
- **Distance:** centimeters, positive for a detected object; **-1** for no echo. A distance of 0 is also treated as no detection.
- **Serial baud:** 9600 by default (must match on both Arduino and Python).
- **Line terminator:** `Serial.println` after each distance. Use a comma separator and **no extra text** in the measurement line.
- **Timing:** send the angle at which the distance was **actually measured**, after the servo has moved/settled, not the next angle you intend to command.
- **Max displayed range:** 100 cm by default; farther detections do not produce red dots unless the `--max-distance` setting is increased.

If the existing Arduino C/C++ program does not already send serial data, integrate this into its `setup()` function:

```cpp
Serial.begin(9600);
```

Then, **after** the program has moved the servo and obtained a sensor reading, add this to its existing scan/measurement routine (use its actual variable names):

```cpp
// actualServoAngle: the current measurement angle, 0..180
// measuredDistanceCm: measured distance in cm; use -1 for no echo
Serial.print(actualServoAngle);
Serial.print(',');
Serial.println(measuredDistanceCm);
```

**Do not replace the teammate's working servo/sensor sketch just to use this PC display.** These lines belong in their existing microcontroller firmware.

## C. Find the Arduino port

With the Arduino plugged in, run:

```powershell
.\.venv\Scripts\python.exe radar_display.py --list-ports
```

Example result: `COM4 - Arduino Uno`. Your actual COM number may differ.

If using Arduino IDE's Serial Monitor to check the measurements, set it to **9600 baud**, verify that each line is `angle,distance`, **then close the Serial Monitor**. Python generally cannot open a COM port already in use.

## D. Test raw readings in Python (recommended)

Replace `COM4` with the port from step C:

```powershell
.\.venv\Scripts\python.exe serial_monitor.py --port COM4 --baud 9600
```

Expected example output:

```text
Angle 45 deg | Distance 30 cm
Angle 90 deg | No echo
```

Press `Ctrl+C` to stop the monitor **before** launching the radar window.

## E. Launch the LIVE radar

```powershell
.\.venv\Scripts\python.exe radar_display.py --port COM4 --baud 9600
```

**Easier option:** double-click `START_LIVE_RADAR.bat` and enter the correct COM port at the prompt (after installing the requirements). `python` must be recognized from Windows.

Useful options:

```powershell
# Show a 200 cm range instead of 100 cm
.\.venv\Scripts\python.exe radar_display.py --port COM4 --baud 9600 --max-distance 200

# Keep the red dots for 2 seconds instead of 1
.\.venv\Scripts\python.exe radar_display.py --port COM4 --baud 9600 --hold-ms 2000
```

The window contains:

- Semicircular grid with distance rings and 0-180 degree markings.
- Green scanning line based on the **last received servo angle**.
- Red dots based on **valid ultrasonic distance measurements** (not simulated targets).
- Current angle and distance, including **No echo** for `-1`/`0` readings.
- **Last Detected:** most recent valid object, retained until a newer detection or until you press **C**.

Press **Esc** or close the window to exit.

**If no data arrives**, the window reports that it is waiting for Arduino data, and the sweep **does not animate on its own**. That's intentional. If the board stops sending, red dots expire after the configured hold time.

## F. Hardware testing checklist

- [ ] Python/Pygame/PySerial installed.
- [ ] Arduino appears in `--list-ports`.
- [ ] Actual firmware outputs newline-terminated `angle,distance` readings at 9600 baud.
- [ ] Arduino IDE Serial Monitor closed before running Python.
- [ ] `serial_monitor.py` prints changing angles and distances.
- [ ] Live radar shows a moving green line that matches servo orientation.
- [ ] A nearby stationary object creates red detections at the appropriate angles/distances.
- [ ] Moving an object changes the red dot position on subsequent scans.
- [ ] `-1` means No echo and does not create a new red dot.
- [ ] `C` clears the Last Detected field; `Esc` closes the display.

## G. Troubleshooting

| Problem | Check |
| --- | --- |
| `ModuleNotFoundError` | Re-run `.\.venv\Scripts\python.exe -m pip install -r requirements.txt`. |
| Cannot open COM port | Correct COM port, USB data cable, drivers, and close other serial monitors. |
| Live window says waiting for first reading | Confirm Arduino sketch is transmitting at matching baud and newline format. Opening serial may briefly reset some Arduinos. |
| Radar line does not move | The Arduino must transmit **updated angle readings**; this program has no simulated motion. |
| Red dots missing | Object must be within `--max-distance`, sensor must report a positive reading, angle must be 0..180. |
| Red dots disappear too fast | Add `--hold-ms 2000`. |
| Dots in wrong direction | Check servo angle convention; display expects 0 right/180 left. |

## H. Data parsing tests (no Arduino needed)

From this folder:

```powershell
.\.venv\Scripts\python.exe -m unittest discover -s tests -v
```

These tests verify incoming packet parsing only; full end-to-end hardware behavior must still be checked on the real radar.

## Files

- `radar_display.py`: **live-only** Pygame radar display; requires `--port` to run.
- `radar_data.py`: validates incoming readings.
- `serial_monitor.py`: diagnostics for the raw Arduino serial stream.
- `START_LIVE_RADAR.bat`: optional Windows launcher.
- `requirements.txt`: Pygame and PySerial dependencies.
- `tests/test_radar_data.py`: incoming data format tests.
- `.gitignore`: keeps caches/virtual environments out of GitHub.

## GitHub handoff

In VS Code: **Source Control > Initialize Repository > Commit > Publish to GitHub**. Upload the **contents of this project folder**, not the extracted `.venv` directory. Send the repository URL to the teammate. The teammate can clone the repository or use **Code > Download ZIP** on GitHub.
