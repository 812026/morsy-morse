# Morsy Morse (`morsy-morse`)

An interactive Arduino/Elegoo Serial game that procedurally generates and blinks alphanumeric Morse code (`A-Z`, `0-9`) on the onboard `LED_BUILTIN` while you decode it in real time.

## Hardware
* Any Elegoo or Arduino-compatible board (UNO R3, Mega 2560, Nano)
* USB cable (zero external wiring required)

## Timing Rules (Default `400ms` Dot)
* **Dot (`.`):** Quick flash (`400ms`)
* **Dash (`-`):** Long hold (`1200ms`, 3× dot length)
* **Letter Gap:** Pause between characters (`800ms`)

## Commands (`9600` Baud)
* `!play` — Starts continuous 1-character real-time sparring mode
* `!quiz` — Generates and blinks a random 2–4 character alphanumeric sequence
* `!repeat` — Replays the current blink sequence
* `!hint` — Prints the `.` and `-` pattern for the current sequence
* `!speed MS` — Adjusts dot duration in milliseconds (e.g., `!speed 400`)
* `!stop` — Exits sparring mode
* `<GUESS>` — Checks your answer and updates your streak
