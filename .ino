#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1 // Use -1 if your OLED doesn't have a reset pin
#define I2C_ADDRESS   0x3C


const int trigPin   = 9;
const int echoPin   = 8;
const int redPin    = 5;
const int greenPin  = 6;
const int bluePin   = 7;
const int buzzerPin = 10;


const int DIST_CLOSE  = 20;
const int DIST_MEDIUM = 50;
const int DIST_FAR    = 100;
const int DIST_SAFE   = 100;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  if(!display.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  display.clearDisplay();
}

void loop() {
  long duration;
  float cm, inch;

  // 1. Get Distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  cm = duration * 0.034 / 2;
  inch = cm / 2.54;

  // 2. Update Display
  updateDisplay(cm, inch);

  // 3. LED Logic (Visual Alerts)
  if (cm < DIST_CLOSE) {
    setColor(255, 0, 0);   // Red
  } else if (cm < DIST_MEDIUM) {
    setColor(0, 0, 255);   // Blue
  } else if (cm < DIST_FAR) {
    setColor(0, 255, 0);   // Green
  } else {
    setColor(0, 0, 0);     // Off
  }

  // 4. Buzzer Logic (Audio Alerts)
  // Note: Using delay here will slow down the screen refresh.
  if (cm < DIST_CLOSE) {
    tone(buzzerPin, 1000); // Constant tone
  } else if (cm < DIST_MEDIUM) {
    playBeep(2, 200);      // 2 short beeps
  } else if (cm < 90) {
    playBeep(1, 500);      // 1 long beep
  } else {
    noTone(buzzerPin);
  }

  delay(100); // Small delay to stabilize readings
}

// --- HELPER FUNCTIONS ---

void updateDisplay(float d_cm, float d_in) {
  display.clearDisplay();
  display.setTextColor(WHITE);
  
  // Header
  display.setTextSize(1);
  display.setCursor(30, 0);
  display.println("Range Finder");

  // CM Value
  display.setTextSize(2);
  display.setCursor(10, 20);
  display.print(d_cm, 1); // 1 decimal place
  display.setCursor(90, 20);
  display.println("cm");

  // Inch Value
  display.setCursor(10, 45);
  display.print(d_in, 1);
  display.setCursor(90, 45);
  display.println("in");
  
  display.display();
}

void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

void playBeep(int count, int duration) {
  for (int i = 0; i < count; i++) {
    tone(buzzerPin, 1000);
    delay(duration);
    noTone(buzzerPin);
    delay(duration);
  }
}
