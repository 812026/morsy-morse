

int dotDelay = 400;
int score = 0;
String target = "";
bool sparringMode = false;

const char* LETTERS[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",    // A-I
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",   // J-R
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."           // S-Z
};

const char* NUMBERS[] = {
  "-----", ".----", "..---", "...--", "....-", // 0-4
  ".....", "-....", "--...", "---..", "----."  // 5-9
};

char randomMorseChar() {
  if (random(0, 10) < 7) {
    return (char)('A' + random(0, 26));
  }
  return (char)('0' + random(0, 10));
}

String generateLiveWord(int minLen, int maxLen) {
  int len = random(minLen, maxLen + 1);
  String built = "";
  for (int i = 0; i < len; i++) {
    built += randomMorseChar();
  }
  return built;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  randomSeed(analogRead(A0) ^ micros());
  Serial.println("=== Morsy Morse: Real-Time Procedural Mode ===");
  Serial.println("Commands: !play | !quiz | !repeat | !hint | !speed MS | !stop");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    input.toUpperCase();
    if (input.length() == 0) return;

    if (input.startsWith("!SPEED ")) {
      int newDelay = input.substring(7).toInt();
      if (newDelay >= 50 && newDelay <= 1500) {
        dotDelay = newDelay;
        Serial.print("Dot timing set to ");
        Serial.print(dotDelay);
        Serial.println(" ms.");
      } else {
        Serial.println("Choose a value between 50 and 1500 ms (e.g. !speed 350).");
      }
      return;
    }

    if (input == "!HINT" && target != "") {
      Serial.print("Pattern: ");
      for (unsigned int i = 0; i < target.length(); i++) {
        char c = target[i];
        if (c >= 'A' && c <= 'Z') Serial.print(LETTERS[c - 'A']);
        else if (c >= '0' && c <= '9') Serial.print(NUMBERS[c - '0']);
        Serial.print("  ");
      }
      Serial.println();
      return;
    }

    if (input == "!STOP") {
      sparringMode = false;
      target = "";
      Serial.println("Stopped. Type !play or !quiz anytime.");
      return;
    }

    if (input == "!PLAY") {
      sparringMode = true;
      nextSparringChar();
      return;
    }

    if (input == "!QUIZ") {
      sparringMode = false;
      target = generateLiveWord(2, 4);
      Serial.println("\n[Live Sequence] Watch the L LED...");
      delay(500);
      blinkSequence(target);
      Serial.println("Type your guess (or !repeat / !hint):");
      return;
    }

    if (input == "!REPEAT" && target != "") {
      Serial.println("Replaying...");
      delay(350);
      blinkSequence(target);
      return;
    }

    if (target != "") {
      if (input == target) {
        score++;
        Serial.print("Hit! Streak: ");
        Serial.println(score);
      } else {
        score = 0;
        Serial.print("Miss — it was ");
        Serial.print(target);
        Serial.println(". Streak reset to 0.");
      }
      target = "";

      if (sparringMode) {
        delay(450);
        nextSparringChar();
      } else {
        Serial.println("Type !play or !quiz for the next round.");
      }
    }
  }
}

void nextSparringChar() {
  target = String(randomMorseChar());
  Serial.println("\n[Sparring] Watch L LED...");
  delay(400);
  blinkSequence(target);
  Serial.println("Your guess (or !repeat / !hint / !stop):");
}

void blinkSequence(const String& seq) {
  for (unsigned int i = 0; i < seq.length(); i++) {
    char c = seq[i];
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
