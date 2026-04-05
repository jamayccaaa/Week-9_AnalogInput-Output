int potPin = A0;       
int buttonPin = 11;     
int greenLed = 9;     
int redLed = 10;  
int lastButtonState = HIGH; // off
int potValue = 0; // potentiometer
int buttonState = 0; 

void setup() { // runs once
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // internal pull-up for button, HIGH by default and LOW when pressed.
 
  lastButtonState = digitalRead(buttonPin);  // saves previous button state (HIGH == not pressed yet)
}

void loop() { // runs continuously

  buttonState = digitalRead(buttonPin); // for the buttons

  if (lastButtonState == HIGH && buttonState == LOW) { // detect button press

    delay(50); // 50ms delay to make sure one press doesn't register multiple times

    potValue = analogRead(potPin); // potentiometer, this controls the 'luck' and the brightness

    for (int i = 0; i < 10; i++) { // for suspense effect, flicker lights for 4 seconds before the result.
      analogWrite(greenLed, 255); 
      analogWrite(redLed, 255);   
      delay(200);                 

      analogWrite(greenLed, 0); 
      analogWrite(redLed, 0);   
      delay(200);                 
    }

    int chance = random(0, 100); // generates a random number from 0-99,to decide whether its green (lucky) or red (unlucky)

    int potLevel = map(potValue, 0, 1023, 0, 2); // gives 3 brightness settings = 0,1,2
    int randomShift = random(0, 2); // randomizes the brightness setting
    int level = constrain(potLevel + randomShift, 0, 2); // brightness randomness, this keeps the brightness level between 0 (dim), 1 (bright), and 2 (very bright)

    int brightness;

    if (level == 0) { // levels of brightness
      brightness = 20;   // dim
    } else if (level == 1) {
      brightness = 140;  // bright
    } else {
      brightness = 255;  // very bright
    }

    if (chance < 50) { // decides if lucky or unlucky, LEDs will not turn ON at the same time
      analogWrite(greenLed, brightness);
      analogWrite(redLed, 0);
    } else {
      analogWrite(redLed, brightness);
      analogWrite(greenLed, 0);
    }

    delay(5000); // show result for 5 seconds before reset 

    analogWrite(greenLed, 0); // turn off LEDs after displaying result (reset state)
    analogWrite(redLed, 0);

    while (digitalRead(buttonPin) == LOW);   // wait until button is released after pressing before flicker so it won’t trigger multiple times
  }

  lastButtonState = buttonState; // saves current button state
}