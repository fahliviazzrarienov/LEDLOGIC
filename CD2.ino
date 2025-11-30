int ledPins[] = {10, 11, 12};

// Button pins and names
int buttonPins[] = {2, 3, 4, 5, 6};
const char* buttonNames[] = {"MAIN", "RED", "BLUE", "GREEN", "YELLOW"};
int totalButtons = 5;

// Colors (R, G, B)
int colors[][3] = {
  {255, 0, 0},      // RED
  {0, 255, 0},      // BLUE
  {0, 0, 255},      // GREEN
  {255, 0, 255},    // YELLOW
  {255, 255, 255},  // WHITE
  {0, 0, 0}         // BLACK
};
const char* colorNames[] = {"red", "blue", "green", "yellow", "white", "black"};

int totalColors = 6;
int colorIndex = 0;          // current color
unsigned long lastChange = 0;

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 3; i++) pinMode(ledPins[i], OUTPUT);
  for (int i = 0; i < totalButtons; i++) pinMode(buttonPins[i], INPUT_PULLUP);

  randomSeed(analogRead(A0));
}

void loop() {
  unsigned long currentTime = millis();

  bool buttonStates[5];
  bool anyButtonPressed = false;

  // Read all button states
  for (int i = 0; i < totalButtons; i++) {
    buttonStates[i] = (digitalRead(buttonPins[i]) == LOW);
    if (buttonStates[i]) anyButtonPressed = true;
  }

  bool specialTriggered = false;

  // --- Correct combo: MAIN + matching color button ---
  if (buttonStates[0]) { // MAIN pressed
    for (int i = 1; i < totalButtons; i++) {
      if (buttonStates[i] && colorIndex == i-1) {
        Serial.println(colorNames[5]);
        CorrectSign();
        specialTriggered = true;
        break;
      }
    }
  }

  // --- Wrong combo: MAIN + other color buttons ---
  if (!specialTriggered && buttonStates[0]) {
    for (int i = 1; i < totalButtons; i++) {
      if (buttonStates[i] && colorIndex != i-1) {
        Serial.println(colorNames[4]);
        WrongSign();
        specialTriggered = true;
        break;
      }
    }
  }

  // --- Normal random color change every 5 seconds ---
  if (currentTime - lastChange >= 5000) {
    lastChange = currentTime;

    int newColor;
    do {
      newColor = random(0, totalColors - 2); // exclude WHITE and BLACK
    } while (newColor == colorIndex);

    colorIndex = newColor;
    Serial.println(colorNames[colorIndex]);
  }

  // Apply current color to LED (common-anode)
  analogWrite(ledPins[0], 255 - colors[colorIndex][0]);
  analogWrite(ledPins[1], 255 - colors[colorIndex][1]);
  analogWrite(ledPins[2], 255 - colors[colorIndex][2]);

  delay(50); // small delay for button debounce
}

// --- Show WHITE for correct combo, then random color ---
void CorrectSign() {
  setLEDColor(colors[4][0], colors[4][1], colors[4][2]); // WHITE
  delay(1000); // 1 sec WHITE
  randomNextColor();
}

// --- Show BLACK for wrong combo, then random color ---
void WrongSign() {
  setLEDColor(colors[5][0], colors[5][1], colors[5][2]); // BLACK
  delay(1000); // 1 sec BLACK
  randomNextColor();
}

// --- Apply color to LED ---
void setLEDColor(int r, int g, int b) {
  analogWrite(ledPins[0], 255 - r);
  analogWrite(ledPins[1], 255 - g);
  analogWrite(ledPins[2], 255 - b);
}

// --- Pick a new random color (exclude WHITE & BLACK) ---
void randomNextColor() {
  int newColor;
  do {
    newColor = random(0, totalColors - 2);
  } while (newColor == colorIndex);

  colorIndex = newColor;
  lastChange = millis();
  Serial.println(colorNames[colorIndex]);
}
