# Morsy Morse (`morsy-morse`)

An interactive Arduino/Elegoo Serial game that blinks words in International Morse Code on the onboard `LED_BUILTIN` while you decode them in the Serial Monitor.

## Hardware
* Any Elegoo or Arduino-compatible board (UNO R3, Mega 2560, Nano)
* USB cable (zero external wiring required)

## Commands (`9600` Baud)
* `!quiz` — Blinks a random word from the pool on `LED_BUILTIN`
* `!repeat` — Replays the current word's blink sequence
* `!add WORD` — Adds a custom word to the runtime pool (up to 20 words)
* `!word WORD` — Quizzes you immediately on a one-off custom word
* `!list` — Displays all active words in the pool
* `!clear` — Empties the word pool
* `<GUESS>` — Checks your answer and updates your streak
