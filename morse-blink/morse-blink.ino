int dotDelay = 200;
int score = 0;
String currentWord = "";

const int MAX_WORDS = 20;
String dynamicWords[MAX_WORDS] = {"HI", "CODE", "RADIO", "ELEGOO", "ARDUINO", "73"};
int wordCount = 6;
int nextSlot = 6;

const char* LETTERS[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",    // A-I
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",   // J-R
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."           // S-Z
};

const char* NUMBERS[] = {
  "-----", ".----", "..---", "...--", "....-", // 0-4
  ".....", "-....", "--...", "---..", "----."  // 5-9
};

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  randomSeed(analogRead(A0));
  Serial.println("=== Elegoo Dynamic Morse Quiz ===");
  Serial.println("Commands: !quiz | !repeat | !add WORD | !word WORD | !list | !clear");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    input.toUpperCase();
    if (input.length() == 0) return;

    if (input.startsWith("!ADD ")) {
      String newWord = cleanWord(input.substring(5));
      if (newWord.length() > 0) {
        addWord(newWord);
      } else {
        Serial.println("Use A-Z or 0-9 only (e.g. !add ORBIT).");
      }
      return;
    }

    if (input.startsWith("!WORD ")) {
      String customWord = cleanWord(input.substring(6));
      if (customWord.length() > 0) {
        runQuizWord(customWord);
      } else {
        Serial.println("Use A-Z or 0-9 only (e.g. !word ORBIT).");
      }
      return;
    }

    if (input == "!LIST") {
      printWordList();
      return;
    }

    if (input == "!CLEAR") {
      wordCount = 0;
      nextSlot = 0;
      Serial.println("Word pool cleared. Add words with !add WORD or quiz one with !word WORD.");
      return;
    }

    if (input == "!QUIZ") {
      if (wordCount == 0) {
        Serial.println("Word pool is empty! Use !add WORD or !word WORD.");
        return;
      }
      int idx = random(0, wordCount);
      runQuizWord(dynamicWords[idx]);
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
      Serial.println("Type !quiz for another word.");
    }
  }
}

String cleanWord(String raw) {
  raw.trim();
  String out = "";
  for (unsigned int i = 0; i < raw.length(); i++) {
    char c = raw[i];
    if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
      out += c;
    }
  }
  return out;
}

void addWord(const String& w) {
  if (wordCount < MAX_WORDS) {
    dynamicWords[wordCount] = w;
    wordCount++;
    nextSlot = wordCount % MAX_WORDS;
  } else {
    dynamicWords[nextSlot] = w;
    nextSlot = (nextSlot + 1) % MAX_WORDS;
  }
  Serial.print("Added word: ");
  Serial.print(w);
  Serial.print(" (pool size: ");
  Serial.print(wordCount);
  Serial.println(")");
}

void printWordList() {
  Serial.print("Words (");
  Serial.print(wordCount);
  Serial.print("/");
  Serial.print(MAX_WORDS);
  Serial.print("): ");
  for (int i = 0; i < wordCount; i++) {
    Serial.print(dynamicWords[i]);
    if (i < wordCount - 1) Serial.print(", ");
  }
  Serial.println();
}

void runQuizWord(const String& word) {
  currentWord = word;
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
