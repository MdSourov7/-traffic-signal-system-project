const int red = 10;
const int yellow = 9;
const int green = 8;
const int buttonPin = 2;

volatile bool buttonPressedFlag = false;

enum TrafficState {RED, RED_YELLOW, GREEN, YELLOW};
TrafficState currentState = RED;

void setup() {

  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);


  pinMode(buttonPin, INPUT_PULLUP);


  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, FALLING);

  Serial.begin(9600);
  Serial.println("Traffic light ready!");
}

void loop() {
  changeLights();
}


void changeLights() {
  go_red(4000);        
  go_yellow_red(2000);   
  go_green(5000);        
  go_yellow(1000);      
}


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

 
  if (buttonPressedFlag) {
    Serial.println("Button pressed during RED+YELLOW: shortening state to 0.5s");
    duration = 500;          
    buttonPressedFlag = false;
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

   
    if (buttonPressedFlag && !extended) {
      Serial.println("Button pressed during GREEN: extending green by 3s");
      milli += 3000;       
      extended = true;
      buttonPressedFlag = false;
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


void buttonISR() {
  buttonPressedFlag = true; 
}
