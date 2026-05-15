// Pin definitions
const int red = 10;
const int yellow = 9;
const int green = 8;
const int buttonPin = 2;

// Flags for interrupt
volatile bool buttonPressedFlag = false;

// Track which state is active
enum TrafficState {RED, RED_YELLOW, GREEN, YELLOW};
TrafficState currentState = RED;

void setup() {
  // LEDs
  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);

  // Button input
  pinMode(buttonPin, INPUT_PULLUP);

  // Interrupt on button press (FALLING = pressed)
  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, FALLING);

  Serial.begin(9600);
  Serial.println("Traffic light ready!");
}

void loop() {
  changeLights();
}

// ---------------- Traffic light sequence ----------------
void changeLights() {
  go_red(4000);          // RED
  go_yellow_red(2000);   // RED+YELLOW
  go_green(5000);        // GREEN
  go_yellow(1000);       // YELLOW
}

// ---------------- Individual states ----------------
void go_red(int delay_red) {
  currentState = RED;
  digitalWrite(red, HIGH);
  digitalWrite(yellow, LOW);
  digitalWrite(green, LOW);
  delay(delay_red);
}

void go_yellow_red(int delay_yellow_red) {
  currentState = RED_YELLOW;
  int duration = delay_yellow_red;

  // If button pressed during RED+YELLOW, shorten duration
  if (buttonPressedFlag) {
    Serial.println("Button pressed during RED+YELLOW: shortening state to 0.5s");
    duration = 500;          // 0.5 s
    buttonPressedFlag = false; // reset flag
  }

  digitalWrite(red, HIGH);
  digitalWrite(yellow, HIGH);
  digitalWrite(green, LOW);
  delay(duration);
}

void go_green(int delay_green) {
  currentState = GREEN;
  digitalWrite(red, LOW);
  digitalWrite(yellow, LOW);
  digitalWrite(green, HIGH);

  bool extended = false;
  int milli = delay_green;

  while (milli > 0) {
    delay(100);
    milli -= 100;

    // If button pressed during GREEN, extend by 3s (once per cycle)
    if (buttonPressedFlag && !extended) {
      Serial.println("Button pressed during GREEN: extending green by 3s");
      milli += 3000;        // extend green
      extended = true;
      buttonPressedFlag = false; // reset flag
    }
  }
}

void go_yellow(int delay_yellow) {
  currentState = YELLOW;
  digitalWrite(red, LOW);
  digitalWrite(yellow, HIGH);
  digitalWrite(green, LOW);
  delay(delay_yellow);
}

// ---------------- Interrupt Service Routine ----------------
void buttonISR() {
  buttonPressedFlag = true; // set flag for main loop to handle
}
