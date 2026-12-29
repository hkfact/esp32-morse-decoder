#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ============================================================
// OLED CONFIGURATION
// ============================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 19
#define OLED_SCL 18

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ============================================================
// BUTTON CONFIGURATION
// ============================================================

const int BUTTON_PIN = 5;

// Button timing
const unsigned long DEBOUNCE_TIME = 40;    // milliseconds
const unsigned long DOT_DASH_TIME = 500;   // < 500 = dot, >= 500 = dash
const unsigned long LETTER_TIMEOUT = 1000; // time to finish a letter
const unsigned long WORD_TIMEOUT = 3000;   // time to finish a word

// ============================================================
// MORSE DATA
// ============================================================

// A-Z
const char* morseLetters[] = {
  ".-",      // A
  "-...",    // B
  "-.-.",    // C
  "-..",     // D
  ".",       // E
  "..-.",    // F
  "--.",     // G
  "....",    // H
  "..",      // I
  ".---",    // J
  "-.-",     // K
  ".-..",    // L
  "--",      // M
  "-.",       // N
  "---",      // O
  ".--.",     // P
  "--.-",     // Q
  ".-.",      // R
  "...",      // S
  "-",        // T
  "..-",      // U
  "...-",     // V
  ".--",      // W
  "-..-",     // X
  "-.--",     // Y
  "--.."      // Z
};

// 0-9
const char* morseNumbers[] = {
  "-----",    // 0
  ".----",    // 1
  "..---",    // 2
  "...--",    // 3
  "....-",    // 4
  ".....",    // 5
  "-....",    // 6
  "--...",    // 7
  "---..",    // 8
  "----."     // 9
};

// ============================================================
// VARIABLES
// ============================================================

// Current Morse character being entered
String currentMorse = "";

// Complete decoded message
String message = "";

// Button debounce variables
bool buttonStableState = HIGH;
bool lastButtonReading = HIGH;

unsigned long lastDebounceTime = 0;
unsigned long buttonPressTime = 0;

// Timing after button release
unsigned long lastReleaseTime = 0;

// Prevent word timeout from repeatedly adding spaces
bool wordSpaceAdded = false;

// ============================================================
// MORSE DECODER
// ============================================================

char decodeMorse(String code) {

  // Search A-Z
  for (int i = 0; i < 26; i++) {
    if (code == morseLetters[i]) {
      return 'A' + i;
    }
  }

  // Search 0-9
  for (int i = 0; i < 10; i++) {
    if (code == morseNumbers[i]) {
      return '0' + i;
    }
  }

  // Invalid Morse sequence
  return '?';
}

// ============================================================
// DISPLAY
// ============================================================

void showDisplay() {

  display.clearDisplay();

  // ----------------------------------------------------------
  // Line 1: Current Morse input
  // ----------------------------------------------------------

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  String morseDisplay = currentMorse;

  if (morseDisplay.length() == 0) {
    morseDisplay = " ";
  }

  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(
    morseDisplay,
    0,
    0,
    &x1,
    &y1,
    &w,
    &h
  );

  int x = (SCREEN_WIDTH - w) / 2;

  display.setCursor(x, 3);
  display.print(morseDisplay);

  // ----------------------------------------------------------
  // Line 2: Current decoded message
  // ----------------------------------------------------------

  display.setTextSize(1);

  String displayMessage = message;

  // If message is longer than screen width, show the end.
  display.getTextBounds(
    displayMessage,
    0,
    0,
    &x1,
    &y1,
    &w,
    &h
  );

  if (w > SCREEN_WIDTH) {

    // Find the portion that fits.
    int startIndex = 0;

    while (startIndex < displayMessage.length()) {

      String test = displayMessage.substring(startIndex);

      display.getTextBounds(
        test,
        0,
        0,
        &x1,
        &y1,
        &w,
        &h
      );

      if (w <= SCREEN_WIDTH) {
        displayMessage = test;
        break;
      }

      startIndex++;
    }
  }

  display.getTextBounds(
    displayMessage,
    0,
    0,
    &x1,
    &y1,
    &w,
    &h
  );

  x = (SCREEN_WIDTH - w) / 2;

  display.setCursor(x, 38);
  display.print(displayMessage);

  // ----------------------------------------------------------
  // Small status line
  // ----------------------------------------------------------

  display.setTextSize(1);

  display.setCursor(0, 56);

  if (currentMorse.length() > 0) {
    display.print("Morse: ");
    display.print(currentMorse);
  } else {
    display.print("Ready...");
  }

  display.display();
}

// ============================================================
// ADD DECODED CHARACTER
// ============================================================

void finishLetter() {

  if (currentMorse.length() == 0) {
    return;
  }

  char decoded = decodeMorse(currentMorse);

  // Add decoded character to message
  message += decoded;

  // Clear current Morse input
  currentMorse = "";

  // Reset word handling
  wordSpaceAdded = false;

  // Remember when the letter was completed
  lastReleaseTime = millis();

  showDisplay();
}

// ============================================================
// BUTTON PRESS HANDLER
// ============================================================

void buttonPressed() {

  buttonPressTime = millis();
}

// ============================================================
// BUTTON RELEASE HANDLER
// ============================================================

void buttonReleased() {

  unsigned long pressDuration = millis() - buttonPressTime;

  // Ignore extremely short accidental presses
  if (pressDuration < 50) {
    return;
  }

  // Short press = DOT
  if (pressDuration < DOT_DASH_TIME) {

    currentMorse += ".";

  }

  // Long press = DASH
  else {

    currentMorse += "-";

  }

  // Reset the letter timeout
  lastReleaseTime = millis();

  // A new character means we have not completed a word yet
  wordSpaceAdded = false;

  showDisplay();
}

// ============================================================
// SETUP
// ============================================================

void setup() {

  // Button is connected between GPIO 5 and GND.
  //
  // INPUT_PULLUP means:
  // Released = HIGH
  // Pressed  = LOW
  //
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // OLED
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    // OLED initialization failed
    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);

  display.setCursor(15, 10);
  display.print("MORSE");

  display.setTextSize(1);
  display.setCursor(28, 38);
  display.print("Ready...");

  display.display();

  delay(1500);

  showDisplay();
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop() {

  unsigned long currentTime = millis();

  // ==========================================================
  // READ BUTTON
  // ==========================================================

  bool reading = digitalRead(BUTTON_PIN);

  // If the reading changed, restart debounce timer
  if (reading != lastButtonReading) {

    lastDebounceTime = currentTime;
  }

  // Only accept the new state after debounce period
  if ((currentTime - lastDebounceTime) > DEBOUNCE_TIME) {

    if (reading != buttonStableState) {

      buttonStableState = reading;

      // ------------------------------------------------------
      // BUTTON PRESSED
      // ------------------------------------------------------

      if (buttonStableState == LOW) {

        buttonPressed();
      }

      // ------------------------------------------------------
      // BUTTON RELEASED
      // ------------------------------------------------------

      else {

        buttonReleased();
      }
    }
  }

  lastButtonReading = reading;

  // ==========================================================
  // AUTOMATIC LETTER DECODING
  // ==========================================================

  if (
    currentMorse.length() > 0 &&
    buttonStableState == HIGH &&
    (currentTime - lastReleaseTime >= LETTER_TIMEOUT)
  ) {

    finishLetter();
  }

  // ==========================================================
  // AUTOMATIC WORD COMPLETION
  // ==========================================================

  if (
    message.length() > 0 &&
    currentMorse.length() == 0 &&
    buttonStableState == HIGH &&
    !wordSpaceAdded &&
    (currentTime - lastReleaseTime >= WORD_TIMEOUT)
  ) {

    // Don't add multiple spaces
    if (message.charAt(message.length() - 1) != ' ') {

      message += ' ';
    }

    wordSpaceAdded = true;

    showDisplay();
  }
}
