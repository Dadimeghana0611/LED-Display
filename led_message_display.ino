


#include <LedControl.h>

// DIN, CLK, CS, number of 8x8 modules
LedControl lc = LedControl(11, 13, 10, 4);

#define WIDTH 32

byte screen[WIDTH];

// Each character is stored as 7 horizontal rows
// Each row uses 5 bits

const byte H[7] = {
  B10001,
  B10001,
  B10001,
  B11111,
  B10001,
  B10001,
  B10001
};

const byte E[7] = {
  B11111,
  B10000,
  B10000,
  B11110,
  B10000,
  B10000,
  B11111
};

const byte L[7] = {
  B11111,
  B10000,
  B10000,
  B10000,
  B10000,
  B10000,
  B10000,

};

const byte O[7] = {
  B01110,
  B10001,
  B10001,
  B10001,
  B10001,
  B10001,
  B01110
};

const byte W[7] = {
   B01010,
   B10101,
   B10101,
   B10101,
   B10001,
   B10001,
   B10001
};

const byte R[7] = {
  B10001,
  B10010,
  B10100,
  B11110,
  B10001,
  B10001, 
  B11110
};

const byte D[7] = {
  B11110,
  B10001,
  B10001,
  B10001,
  B10001,
  B10001,
  B11110
};

const char message[] = "HELLO WORLD";

// Return character pattern
const byte* getCharacter(char ch) {
  switch (ch) {
    case 'H': return H;
    case 'E': return E;
    case 'L': return L;
    case 'O': return O;
    case 'W': return W;
    case 'R': return R;
    case 'D': return D;
    default: return NULL;
  }
}

// Convert horizontal character rows into vertical columns
void convertToColumns(const byte pattern[], byte columns[]) {

  for (int col = 0; col < 5; col++) {

    byte columnData = 0;

    for (int row = 0; row < 7; row++) {

      if (pattern[row] & (1 << (4 - col))) {
        columnData |= (1 << row);
      }
    }

    columns[col] = columnData;
  }
}

// Send data to four matrix modules
void refreshDisplay() {

  for (int device = 0; device < 4; device++) {

    for (int col = 0; col < 8; col++) {

      lc.setColumn(
        device,
        col,
        screen[device * 8 + col]
      );
    }
  }
}

// Shift the message one column left
void scrollColumn(byte newData) {

  for (int i = 0; i < WIDTH - 1; i++) {
    screen[i] = screen[i + 1];
  }

  screen[WIDTH - 1] = newData;

  refreshDisplay();
  delay(120);
}

// Scroll complete message
void scrollMessage() {

  // Blank beginning
  for (int i = 0; i < WIDTH; i++) {
    scrollColumn(0);
  }

  for (int i = 0; message[i] != '\0'; i++) {

    const byte* pattern = getCharacter(message[i]);

    if (pattern != NULL) {

      byte columns[5];

      convertToColumns(pattern, columns);

      for (int j = 0; j < 5; j++) {
        scrollColumn(columns[j]);
      }
    }

    // Space between letters
    scrollColumn(0);
    scrollColumn(0);
  }

  // Blank ending
  for (int i = 0; i < WIDTH; i++) {
    scrollColumn(0);
  }
}

void setup() {

  for (int i = 0; i < 4; i++) {

    lc.shutdown(i, false);
    lc.setIntensity(i, 6);
    lc.clearDisplay(i);
  }

  for (int i = 0; i < WIDTH; i++) {
    screen[i] = 0;
  }

  Serial.begin(9600);
  Serial.println("Horizontal LED Message Display");
}

void loop() {

  scrollMessage();

}
