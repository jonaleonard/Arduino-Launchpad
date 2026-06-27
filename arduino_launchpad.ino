#include <Keypad.h>

const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','4'},
  {'5','6','7','8'},
  {'9','A','B','C'},
  {'D','E','F','G'}
};
byte rowPins[4] = {2, 3, 4, 5};
byte colPins[4] = {6, 7, 8, 9};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

int noteMap[16] = {60,61,62,63, 64,65,66,67, 68,69,70,71, 72,73,74,75};
char keyList[16] = {'1','2','3','4','5','6','7','8','9','A','B','C','D','E','F','G'};

int getNoteIndex(char k) {
  for (int i = 0; i < 16; i++) {
    if (keyList[i] == k) return i;
  }
  return -1;
}

void noteOn(byte note, byte vel) {
  Serial.write(0x90);  // Note On, channel 1
  Serial.write(note);
  Serial.write(vel);
}

void noteOff(byte note) {
  Serial.write(0x80);  // Note Off, channel 1
  Serial.write(note);
  Serial.write(0x00);
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  if (keypad.getKeys()) {
    for (int i = 0; i < LIST_MAX; i++) {
      if (keypad.key[i].stateChanged) {
        int idx = getNoteIndex(keypad.key[i].kchar);
        if (idx == -1) continue;
        byte note = noteMap[idx];
        if (keypad.key[i].kstate == PRESSED)  noteOn(note, 100);
        if (keypad.key[i].kstate == RELEASED) noteOff(note);
      }
    }
  }
}
