#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// =====================================
// SMART PILL DISPENSER
// Arduino UNO + LCD 16x2 I2C
// =====================================

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo motors
Servo servo1;
Servo servo2;
Servo servo3;

// Servo pins
const int SERVO1_PIN = 9;
const int SERVO2_PIN = 10;
const int SERVO3_PIN = 11;

// Output pins
const int BUZZER = 8;
const int RED_LED = 2;
const int GREEN_LED = 3;
const int YELLOW_LED = 4;

// Button pins
const int ACK_BUTTON = A0;
const int TEST_BUTTON = A1;
const int DISPLAY_MENU_BUTTON = A2;

// Servo positions
const int CLOSED_ANGLE = 0;
const int OPEN_ANGLE = 90;

// Medication schedules (simulation)
const unsigned long schedule[3] = {
  30000UL,  // Medication 1 - 30 seconds
  60000UL,  // Medication 2 - 60 seconds
  90000UL   // Medication 3 - 90 seconds
};

// Medication status
bool dispensed[3] = {
  false, false, false
};

bool alarmActive = false;
bool gateOpen = false;

int activeMedication = -1;
int menuPage = 0;

// Time variables
unsigned long startTime = 0;
unsigned long gateOpenedAt = 0;
unsigned long lastLCDUpdate = 0;
unsigned long lastBuzzUpdate = 0;

// Buzzer status
bool buzzerOn = false;

// Previous button states
bool previousAck = HIGH;
bool previousTest = HIGH;
bool previousDisplayMenu = HIGH;

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Initialize servos
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  servo3.attach(SERVO3_PIN);

  // Configure outputs
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);

  // Configure buttons
  pinMode(ACK_BUTTON, INPUT_PULLUP);
  pinMode(TEST_BUTTON, INPUT_PULLUP);
  pinMode(DISPLAY_MENU_BUTTON, INPUT_PULLUP);

  // Close all gates
  closeAllGates();

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, HIGH);

  // Welcome message
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMART PILL");

  lcd.setCursor(0, 1);
  lcd.print("DISPENSER");

  Serial.println("======================");
  Serial.println("SMART PILL DISPENSER");
  Serial.println("System initialized");
  Serial.println("======================");

  delay(2000);

  startTime = millis();
  lcd.clear();
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  unsigned long now = millis();
  unsigned long elapsed = now - startTime;

  readButtons();
  checkMedicationSchedule(elapsed);
  updateGate(now);
  updateAlarm(now);
  updateLCD(now);
}

// =====================================
// MEDICATION SCHEDULE
// =====================================

void checkMedicationSchedule(unsigned long elapsed) {

  // Wait until current alarm is acknowledged
  if (alarmActive || gateOpen) {
    return;
  }

  for (int i = 0; i < 3; i++) {

    if (!dispensed[i] &&
        elapsed >= schedule[i]) {

      activeMedication = i;
      dispensed[i] = true;

      activateMedication(i);
      break;
    }
  }
}

// =====================================
// ACTIVATE MEDICATION
// =====================================

void activateMedication(int medication) {

  alarmActive = true;
  gateOpen = true;

  gateOpenedAt = millis();

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);

  // Open the appropriate compartment
  openGate(medication);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("MEDICATION ");
  lcd.print(medication + 1);

  lcd.setCursor(0, 1);
  lcd.print("DISPENSING...");

  Serial.println();
  Serial.println("MEDICATION ALERT");

  Serial.print("Compartment: ");
  Serial.println(medication + 1);

  Serial.println("Dispensing medication...");

  // Simulated phone notification
  Serial.println(
    "[PHONE NOTIFICATION SIMULATED]"
  );

  Serial.print("Medication ");
  Serial.print(medication + 1);
  Serial.println(" is ready.");
}

// =====================================
// SERVO CONTROL
// =====================================

void openGate(int medication) {

  if (medication == 0) {
    servo1.write(OPEN_ANGLE);
  }

  else if (medication == 1) {
    servo2.write(OPEN_ANGLE);
  }

  else if (medication == 2) {
    servo3.write(OPEN_ANGLE);
  }
}

void closeAllGates() {

  servo1.write(CLOSED_ANGLE);
  servo2.write(CLOSED_ANGLE);
  servo3.write(CLOSED_ANGLE);
}

// =====================================
// AUTOMATIC GATE CLOSING
// =====================================

void updateGate(unsigned long now) {

  // Close gate after 2 seconds
  if (gateOpen &&
      now - gateOpenedAt >= 2000UL) {

    closeAllGates();
    gateOpen = false;

    Serial.println("Gate closed.");

    if (alarmActive) {
      Serial.println(
        "Press ACK to acknowledge."
      );
    }
  }
}

// =====================================
// BUZZER ALARM
// =====================================

void updateAlarm(unsigned long now) {

  if (alarmActive) {

    if (now - lastBuzzUpdate >= 500UL) {

      lastBuzzUpdate = now;
      buzzerOn = !buzzerOn;

      if (buzzerOn) {
        tone(BUZZER, 1000);
      }

      else {
        noTone(BUZZER);
      }
    }
  }

  else {
    noTone(BUZZER);
    buzzerOn = false;
  }
}

// =====================================
// BUTTON FUNCTIONS
// ACK / TEST / DISPLAY MENU
// =====================================

void readButtons() {

  bool ackState =
    digitalRead(ACK_BUTTON);

  bool testState =
    digitalRead(TEST_BUTTON);

  bool displayMenuState =
    digitalRead(DISPLAY_MENU_BUTTON);

  // ---------------------------------
  // ACK BUTTON - A0
  // Acknowledge medication reminder
  // ---------------------------------

  if (previousAck == HIGH &&
      ackState == LOW) {

    if (alarmActive && !gateOpen) {

      alarmActive = false;

      noTone(BUZZER);
      buzzerOn = false;

      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(YELLOW_LED, LOW);

      Serial.print("Medication ");
      Serial.print(activeMedication + 1);

      Serial.println(
        " reminder acknowledged."
      );

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("MEDICATION");

      lcd.setCursor(0, 1);
      lcd.print("ACKNOWLEDGED");
    }
  }

  // ---------------------------------
  // TEST BUTTON - A1
  // Manually test the servo gates
  // ---------------------------------

  if (previousTest == HIGH &&
      testState == LOW) {

    if (!alarmActive && !gateOpen) {

      static int testGate = 0;

      Serial.print("Testing gate: ");
      Serial.println(testGate + 1);

      openGate(testGate);

      gateOpen = true;
      gateOpenedAt = millis();

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("GATE TEST");

      lcd.setCursor(0, 1);
      lcd.print("SERVO ");
      lcd.print(testGate + 1);

      testGate = (testGate + 1) % 3;
    }
  }

  // ---------------------------------
  // DISPLAY MENU BUTTON - A2
  // Navigate between LCD screens
  // ---------------------------------

  if (previousDisplayMenu == HIGH &&
      displayMenuState == LOW) {

    menuPage = (menuPage + 1) % 2;

    lcd.clear();

    Serial.print("Display Menu - Page ");
    Serial.println(menuPage + 1);
  }

  previousAck = ackState;
  previousTest = testState;
  previousDisplayMenu = displayMenuState;
}

// =====================================
// LCD DISPLAY
// =====================================

void updateLCD(unsigned long now) {

  if (now - lastLCDUpdate < 500UL) {
    return;
  }

  lastLCDUpdate = now;

  // Medication alarm display
  if (alarmActive) {

    lcd.setCursor(0, 0);

    lcd.print("MEDICATION ");
    lcd.print(activeMedication + 1);
    lcd.print("    ");

    lcd.setCursor(0, 1);

    if (gateOpen) {
      lcd.print("DISPENSING...   ");
    }

    else {
      lcd.print("PRESS ACK       ");
    }

    return;
  }

  unsigned long elapsedSeconds =
    (now - startTime) / 1000UL;

  // Display Menu - Page 1
  if (menuPage == 0) {

    lcd.setCursor(0, 0);

    lcd.print("TIME: ");
    lcd.print(elapsedSeconds);
    lcd.print("s      ");

    lcd.setCursor(0, 1);
    lcd.print("SYSTEM READY    ");
  }

  // Display Menu - Page 2
  else {

    int completed = 0;

    for (int i = 0; i < 3; i++) {

      if (dispensed[i]) {
        completed++;
      }
    }

    lcd.setCursor(0, 0);

    lcd.print("DOSES: ");
    lcd.print(completed);
    lcd.print("/3       ");

    lcd.setCursor(0, 1);
    lcd.print("STATUS: ACTIVE  ");
  }

  if (!gateOpen) {
    digitalWrite(YELLOW_LED, HIGH);
  }
}

// =====================================
// END OF PROGRAM
// =====================================
