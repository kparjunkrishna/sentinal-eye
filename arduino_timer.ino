#include <Adafruit_GFX.h>    
#include <Adafruit_ST7735.h> 
#include <SPI.h>


#define TFT_CS    10
#define TFT_RST    9
#define TFT_DC     8

const int trigPin = 2;
const int echoPin = 3;


const int b1High = 6;  const int b1Low = 7; 
const int b2High = A1; const int b2Low = A2; 
const int ledHigh = 4; const int ledLow = 5; 

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// --- SETTINGS & TIMERS ---
const int alertDistance = 18; 
unsigned long previousFlashMillis = 0;
unsigned long previousDisplayMillis = 0; // Timer for display refresh
const int displayDelay = 250;           // Update screen every 250ms
bool alertToggle = LOW;

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  pinMode(b1High, OUTPUT); pinMode(b1Low, OUTPUT);
  pinMode(b2High, OUTPUT); pinMode(b2Low, OUTPUT);
  pinMode(ledHigh, OUTPUT); pinMode(ledLow, OUTPUT);

  tft.initR(INITR_GREENTAB); 
  tft.setRotation(1); 
  tft.fillScreen(ST7735_BLACK);

  tft.setCursor(30, 15);
  tft.setTextColor(ST7735_WHITE);
  tft.setTextSize(1);
  tft.print("DISTANCE MONITOR");
}

void loop() {
  unsigned long currentMillis = millis();

  // 1. High-Speed Sensor Reading (Safety first)
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 30000);
  long inches = duration / 148;

  // 2. Instant Alert Logic (Buzzers)
  if (inches > 0 && inches <= alertDistance) {
    digitalWrite(b1High, HIGH); digitalWrite(b1Low, LOW);
    digitalWrite(b2High, HIGH); digitalWrite(b2Low, LOW);

    // Fast Flicker for LED and Screen Color (100ms)
    if (currentMillis - previousFlashMillis >= 100) {
      previousFlashMillis = currentMillis;
      alertToggle = !alertToggle; 
      digitalWrite(ledHigh, alertToggle);
      
      // Update screen immediately if flashing
      updateDisplay(inches, alertToggle ? ST7735_RED : ST7735_WHITE);
    }
  } 
  else {
    // Safe Mode
    digitalWrite(b1High, LOW);
    digitalWrite(b2High, LOW);
    digitalWrite(ledHigh, LOW);
    
    
    if (currentMillis - previousDisplayMillis >= displayDelay) {
      previousDisplayMillis = currentMillis;
      updateDisplay(inches, ST7735_GREEN);
    }
  }

  delay(10); 
}


void updateDisplay(long dist, uint16_t color) {

  tft.fillRect(15, 35, 130, 60, ST7735_BLACK);
  
  tft.setCursor(35, 45);
  tft.setTextColor(color);
  tft.setTextSize(5); 
  
  if (dist <= 0 || dist > 200) {
    tft.print("--");
  } else {
    tft.print(dist);
  }
  
  tft.setTextSize(2);
  tft.print(" in");
}