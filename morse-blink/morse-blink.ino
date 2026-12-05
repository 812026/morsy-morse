int dotDelay = 200;
int score = 0;
String currentWord = "";

const char* LETTERS[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",    // A-I
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",   // J-R
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."           // S-Z
};

const char* NUMBERS[] = {
  "-----", ".----", "..---", "...--", "....-", // 0-4
  ".....", "-....", "--...", "---..", "----."  // 5-9
};

const char* WORD_BANK[] = {"HI", "CODE", "RADIO", "ELEGOO", "ARDUINO", "73"};
const int BANK_SIZE = 6;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  randomSeed(analogRead(A0));
  Serial.println("=== Elegoo Morse Code Quiz ===");
  Serial.println("Type !quiz to start a round (or !repeat to replay the blinks).");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    input.toUpperCase();
    if (input.length() == 0) return;

    if (input == "!QUIZ") {
      startRound();
      return;
    }

    if (input == "!REPEAT" && currentWord != "") {
      Serial.println("Replaying...");
      delay(400);
      blinkWord(currentWord);
      return;
    }

    if (currentWord != "") {
      if (input == currentWord) {
        score++;
        Serial.print("Correct! Streak: ");
        Serial.println(score);
      } else {
        score = 0;
        Serial.print("Not quite — it was ");
        Serial.print(currentWord);
        Serial.println(". Streak reset to 0.");
      }
      currentWord = "";
      Serial.println("Type !quiz for the next word.");
    }
  }
}

void startRound() {
  currentWord = WORD_BANK[random(0, BANK_SIZE)];
  Serial.println("\nWatch the onboard L LED...");
  delay(600);
  blinkWord(currentWord);
  Serial.println("Type your guess (or !repeat to watch again):");
}

void blinkWord(const String& word) {
  for (unsigned int i = 0; i < word.length(); i++) {
    char c = word[i];
    if (c >= 'A' && c <= 'Z') {
      flashCode(LETTERS[c - 'A']);
    } else if (c >= '0' && c <= '9') {
      flashCode(NUMBERS[c - '0']);
    }
  }
}

void flashCode(const char* code) {
  for (int i = 0; code[i] != '\0'; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(code[i] == '-' ? dotDelay * 3 : dotDelay);
    digitalWrite(LED_BUILTIN, LOW);
    delay(dotDelay);
  }
  delay(dotDelay * 2);
}
