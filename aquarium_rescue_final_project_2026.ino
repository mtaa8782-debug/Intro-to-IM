// the pins I used
const int JOYSTICK_Y_PIN = A1;
const int BUTTON_PIN = 2;
const int BUTTON_LIGHT_PIN = 5;

// for Serial
const long BAUD_RATE = 9600; // I matched this with the Baude rate in my p5
const int UNUSED_X_VALUE = 0; // this is a placeholder for the joystick X-axis which i dont need 
const int SEND_DELAY_MS = 20; // for waiting between messages (about 50 messages a second)

// for the commands that p5 sends back here to Arduino and for the button light to be on or off 
//based on rescuing a jelly fosh or not
const char LIGHT_ON_COMMAND = '1';
const char LIGHT_OFF_COMMAND = '0';

void setup() {
  Serial.begin(BAUD_RATE);

  // an INPUT_PULLUP for the button to read HIGH (1) when not pressed and LOW (0) when pressed
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUTTON_LIGHT_PIN, OUTPUT);

  digitalWrite(BUTTON_LIGHT_PIN, LOW);
}

void loop() {
  int yValue = analogRead(JOYSTICK_Y_PIN);
  int buttonState = digitalRead(BUTTON_PIN);

  // sending "x,y,button" to p5 in this format "0,512,1"
  Serial.print(UNUSED_X_VALUE);
  Serial.print(",");
  Serial.print(yValue);
  Serial.print(",");
  Serial.println(buttonState);

  // for reading every command and waiting from p5 (does not wait if there is none)
  while (Serial.available() > 0) {
    char command = Serial.read();

    if (command == LIGHT_ON_COMMAND) {
      digitalWrite(BUTTON_LIGHT_PIN, HIGH);
    }

    if (command == LIGHT_OFF_COMMAND) {
      digitalWrite(BUTTON_LIGHT_PIN, LOW);
    }
    // that any other character (like the newline) is ignored.
  }

  delay(SEND_DELAY_MS);
}