#include <RTC.h>
#include <TM1637Display.h>
#include <Servo.h>

#define CLK        2
#define DIO        3
#define BUZZER     8
#define SERVO_PIN  4
#define MANUAL_BTN 12

const int OPEN_ANGLE   = 95;    // lid open
const int CLOSED_ANGLE = 0;     // lid closed

const int ALARM_COUNT = 3;
const int button[ALARM_COUNT]    = { 9, 10, 11 };
const int led[ALARM_COUNT]       = { 5, 6, 7 };
const int alarmHour[ALARM_COUNT] = {  }; // Add 3 Hour time
const int alarmMin[ALARM_COUNT]  = {  }; // Add 3 minute time

const unsigned long CLOSE_DELAY = 1000; 

TM1637Display display(CLK, DIO);
Servo lidServo;

unsigned long lastBlink  = 0;
unsigned long lastBeep   = 0;
unsigned long lastServo  = 0;
unsigned long lastDebug  = 0;
unsigned long lastManualPress = 0;
unsigned long closeAt    = 0;

bool colon = false;
bool buzzerOn = false;
int silencedAlarm = -1;
int activeAlarm   = -1;
bool lastBtn[ALARM_COUNT];

bool manualOpen    = false;    
bool lastManualBtn = HIGH;
bool closePending  = false;    

int servoPos    = CLOSED_ANGLE;
int servoTarget = CLOSED_ANGLE;

void setup() {
  Serial.begin(9600);
  Serial.println("BOOT");

  pinMode(MANUAL_BTN, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  for (int i = 0; i < ALARM_COUNT; i++) {
    pinMode(button[i], INPUT_PULLUP);
    pinMode(led[i], OUTPUT);
    lastBtn[i] = digitalRead(button[i]);
  }

  lidServo.attach(SERVO_PIN);
  lidServo.write(CLOSED_ANGLE);

  display.setBrightness(5);
  RTC.begin();

  // Set RTC to compile time
  int h, mi, sec;
  sscanf(__TIME__, "%d:%d:%d", &h, &mi, &sec);
  sec += 8;
  if (sec >= 60) { sec -= 60; mi++; }
  if (mi >= 60)  { mi -= 60;  h++; }
  if (h >= 24)   { h = 0; }

  RTCTime startTime(1, Month::JANUARY, 2026, h, mi, sec,
                    DayOfWeek::THURSDAY, SaveLight::SAVING_TIME_INACTIVE);
  RTC.setTime(startTime);
}

void loop() {
  RTCTime now;
  RTC.getTime(now);
  int hour   = now.getHour();
  int minute = now.getMinutes();

  // Display
  if (millis() - lastBlink >= 500) {
    lastBlink = millis();
    colon = !colon;
    display.showNumberDecEx(hour * 100 + minute,
                            colon ? 0b01000000 : 0, true);
  }

  // Manual button: toggle on each new press (edge detect + 50 ms debounce)
  bool manualBtn = digitalRead(MANUAL_BTN);
  if (lastManualBtn == HIGH && manualBtn == LOW &&
      millis() - lastManualPress > 50) {
    lastManualPress = millis();
    manualOpen = !manualOpen;
  }
  lastManualBtn = manualBtn;

  // Which alarm is active right now?
  activeAlarm = -1;
  for (int i = 0; i < ALARM_COUNT; i++) {
    if (hour == alarmHour[i] && minute == alarmMin[i]) {
      activeAlarm = i;
      break;
    }
  }
  if (activeAlarm == -1) silencedAlarm = -1;

  // Alarm buttons: pressing the active alarm's button silences it
  // and starts the 1.5 s timer before the lid closes
  for (int i = 0; i < ALARM_COUNT; i++) {
    bool btn = digitalRead(button[i]);
    if (lastBtn[i] == HIGH && btn == LOW && i == activeAlarm) {
      silencedAlarm = activeAlarm;
      closePending = true;
      closeAt = millis() + CLOSE_DELAY;
    }
    lastBtn[i] = btn;
  }

  bool ringing = (activeAlarm != -1 && activeAlarm != silencedAlarm);

  // Buzzer
  if (ringing) {
    if (millis() - lastBeep >= 100) {
      lastBeep = millis();
      buzzerOn = !buzzerOn;
      digitalWrite(BUZZER, buzzerOn);
    }
  } else {
    buzzerOn = false;
    digitalWrite(BUZZER, LOW);
  }

  // End the close-delay wait once 1.5 s have passed
  if (closePending && millis() >= closeAt) {
    closePending = false;
  }

  // Lid target: open if ringing, manual mode on, or waiting to close
  servoTarget = (ringing || manualOpen || closePending) ? OPEN_ANGLE : CLOSED_ANGLE;

  // LEDs: only the ringing alarm's LED is on
  for (int i = 0; i < ALARM_COUNT; i++) {
    digitalWrite(led[i], (ringing && i == activeAlarm) ? HIGH : LOW);
  }

  // Move servo 1 degree every 20 ms toward the target (non-blocking)
  if (servoPos != servoTarget && millis() - lastServo >= 20) {
    lastServo = millis();
    servoPos += (servoTarget > servoPos) ? 1 : -1;
    lidServo.write(servoPos);
  }

  // Debug
  if (millis() - lastDebug >= 1000) {
    lastDebug = millis();
    Serial.print(hour); Serial.print(':'); Serial.print(minute);
    Serial.print("  active="); Serial.print(activeAlarm);
    Serial.print("  silenced="); Serial.print(silencedAlarm);
    Serial.print("  manual="); Serial.print(manualOpen);
    Serial.print("  servo="); Serial.println(servoPos);
  }
}
