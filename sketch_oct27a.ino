#include <Keypad.h>
#include <HID-Project.h>
#include <HID-Settings.h>

const byte ROWS = 4;
const byte COLS = 3;

char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

byte rowPins[ROWS] = {3, 4, 5, 6};
byte colPins[COLS] = {7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Rotary Encoder
#define CLK 14   // A0
#define DT 15    // A1
#define SW 16    // A2

int lastStateCLK;
int currentStateCLK;
unsigned long lastButtonPress = 0;

void setup() {
  BootKeyboard.begin();
  Consumer.begin();

  pinMode(CLK, INPUT_PULLUP);
  pinMode(DT, INPUT_PULLUP);
  pinMode(SW, INPUT_PULLUP);

  lastStateCLK = digitalRead(CLK);
}
void launchUrl(const char* url) {
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('r');
  delay(50); 
  Keyboard.releaseAll(); 
  
  delay(300); 
  
  Keyboard.print(url);
  
  delay(100); 
  Keyboard.press(KEY_RETURN);
  Keyboard.release(KEY_RETURN);
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    switch (key) {
      // --- Workflow Shortcuts ---
      case '1': BootKeyboard.press(KEY_LEFT_CTRL); BootKeyboard.press('n'); BootKeyboard.releaseAll(); break;
      case '2': BootKeyboard.press(KEY_LEFT_CTRL); BootKeyboard.press('t'); BootKeyboard.releaseAll(); break;
      case '3': BootKeyboard.press(KEY_LEFT_CTRL); BootKeyboard.press('w'); BootKeyboard.releaseAll(); break;
      case '4': BootKeyboard.press(KEY_LEFT_CTRL); BootKeyboard.press('z'); BootKeyboard.releaseAll(); break;
      case '5': BootKeyboard.press(KEY_LEFT_CTRL); BootKeyboard.press('y'); BootKeyboard.releaseAll(); break;
      case '6': BootKeyboard.press(KEY_LEFT_CTRL); BootKeyboard.press('s'); BootKeyboard.releaseAll(); break;

      // --- Websites ---
      case '7': launchUrl("https://www.youtube.com\n"); break;
      case '8': launchUrl("https://www.instagram.com\n"); break;
      case '9': launchUrl("https://www.linkedin.com\n"); break;
  
      // --- System Shortcuts ---
      case '*': BootKeyboard.press(KEY_LEFT_GUI); BootKeyboard.press('l'); BootKeyboard.releaseAll(); break;  // Lock
      case '#': BootKeyboard.press(KEY_LEFT_ALT); BootKeyboard.press(KEY_F4); BootKeyboard.releaseAll(); break; // Close
    }
  }

  // === Rotary Encoder Volume Control ===
  currentStateCLK = digitalRead(CLK);
  if (currentStateCLK != lastStateCLK && currentStateCLK == LOW) {
    if (digitalRead(DT) == HIGH) {
      Consumer.write(MEDIA_VOLUME_UP);
    } else {
      Consumer.write(MEDIA_VOLUME_DOWN);
    }
  }
  lastStateCLK = currentStateCLK;

  // Encoder Button -> Mute
  if (digitalRead(SW) == LOW) {
    if (millis() - lastButtonPress > 250) {
      Consumer.write(MEDIA_VOLUME_MUTE);
      lastButtonPress = millis();
    }
  }
}
