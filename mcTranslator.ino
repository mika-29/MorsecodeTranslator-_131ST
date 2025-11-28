#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int ledPin = 13;
int dotDelay = 300;

// Morse code for A-Z
const char* lettersMorse[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
};

// T9 mapping keys 2-9
const String t9[] = {
  "ABC",   // 2
  "DEF",   // 3
  "GHI",   // 4
  "JKL",   // 5
  "MNO",   // 6
  "PQRS",  // 7
  "TUV",   // 8
  "WXYZ"   // 9
};

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {2,3,4,5};
byte colPins[COLS] = {6,7,8,9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String currentWord = "";
char lastKey = NO_KEY;
int keyPressCount = 0;
unsigned long lastPressTime = 0;
const unsigned long timeout = 800; // 1 sec to confirm letter

void setup() {
  pinMode(ledPin, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.print("Text -> Morse: ");
  delay(2000);
  lcd.clear();
  lcd.print("Enter Text:");
}

void loop() {
  char key = keypad.getKey();
  unsigned long now = millis();

  // Timeout: confirm letter after 1 second
  if (lastKey != NO_KEY && (now - lastPressTime > timeout)) {
    addLetter(lastKey, keyPressCount);
    lastKey = NO_KEY;
    keyPressCount = 0;
  }

  if (key) {
    if (key >= '2' && key <= '9') { // keys with letters
      if (key == lastKey) keyPressCount++; // cycle letters
      else {
        if (lastKey != NO_KEY) addLetter(lastKey, keyPressCount);
        lastKey = key;
        keyPressCount = 0;
      }
      lastPressTime = now;
    } 
    else if (key == '*') { // backspace
      if (currentWord.length() > 0) currentWord.remove(currentWord.length() - 1);
      updateLCD();
    } 
    else if (key == '#') { // finish word
      if (lastKey != NO_KEY) addLetter(lastKey, keyPressCount);
      lastKey = NO_KEY;
      keyPressCount = 0;
      flashWordMorse(currentWord);
      currentWord = "";
      lcd.clear();
      lcd.print("Type word:");
    }
  }
}


void addLetter(char key, int count) {
  int index = key - '2'; // map key to t9 array
  if (index >= 0 && index < 😎 {
    String letters = t9[index];
    char letter = letters[count % letters.length()];
    currentWord += letter;
    updateLCD();
  }
}

void updateLCD() {
  lcd.setCursor(0, 1);
  lcd.print("                "); // clear line
  lcd.setCursor(0, 1);
  lcd.print(currentWord);
}

void flashWordMorse(String word) {
  for (int i = 0; i < word.length(); i++) {
    char ch = toupper(word[i]);
    if (ch >= 'A' && ch <= 'Z') {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Letter: ");
      lcd.print(ch);
      lcd.setCursor(0, 1);
      flashSequence(lettersMorse[ch - 'A']);
      delay(800); // pause between letters
    } 
  }
}

void flashSequence(const char* sequence) {
  int i = 0;
  while (sequence[i] != '\0') {
    lcd.print(sequence[i]);
    digitalWrite(ledPin, HIGH);
    if (sequence[i] == '.') delay(dotDelay);
    else delay(dotDelay * 3);
    digitalWrite(ledPin, LOW);
    delay(dotDelay);
    i++;
  }
}