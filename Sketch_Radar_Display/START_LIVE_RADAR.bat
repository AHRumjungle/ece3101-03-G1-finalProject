@echo off
cd /d "%~dp0"
echo ARDUINO RADAR - LIVE DATA ONLY
echo First connect the Arduino with a USB data cable.
echo.
python radar_display.py --list-ports
echo.
set /p PORT=Type your Arduino COM port (example COM4): 
if "%PORT%"=="" (
    echo No COM port entered.
    pause
    exit /b 1
)
python radar_display.py --port %PORT% --baud 9600
pause
