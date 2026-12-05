# Elegoo Morse Code Quiz

An interactive Arduino/Elegoo Serial game that blinks random words in International Morse Code on the onboard `LED_BUILTIN` while you decode them in the Serial Monitor.

## Hardware
* Any Elegoo or Arduino-compatible board (UNO R3, Mega 2560, Nano)
* USB cable (zero external wiring required)

## Commands (`9600` Baud)
* `!quiz` — Blinks a random word on `LED_BUILTIN`
* `!repeat` — Replays the current word's blink sequence
* `<GUESS>` — Checks your answer and updates your streak
