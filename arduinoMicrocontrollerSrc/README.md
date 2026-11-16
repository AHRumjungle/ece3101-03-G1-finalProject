# To Build using arduino-cli

To Find board and FQBN
```bash
arduino-cli board list
```


Example:

```bash
arduino-cli compile --upload -p /dev/ttyACM0 --fqbn arduino:avr:mega ./arduinoMicrocontrollerSrc/

```