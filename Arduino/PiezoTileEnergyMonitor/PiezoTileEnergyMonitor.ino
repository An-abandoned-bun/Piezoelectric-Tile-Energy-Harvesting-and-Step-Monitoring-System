/*
  Piezo Tile Energy Monitor
  Board: Arduino Uno
  Sensors: 6 piezoelectric floor tiles + 1 storage capacitor monitor
  Output: Serial Monitor + red LED on every step
  Optional: 16x2 I2C LCD

  IMPORTANT:
  Piezo tiles can create voltage spikes much higher than 5V.
  Do NOT connect piezo wires directly to Arduino pins.
  Use rectifier + voltage divider + 5.1V zener/clamp protection.
*/

#define USE_LCD 0  // set to 1 if using LiquidCrystal_I2C LCD

#if USE_LCD
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
#endif

const byte MUX_SIG = A0;   // CD4051/74HC4051 common output
const byte MUX_S0  = 2;
const byte MUX_S1  = 3;
const byte MUX_S2  = 4;
const byte STEP_LED = 8;

const byte PIEZO_CHANNELS[6] = {0, 1, 2, 3, 4, 5};
const byte CAP_CHANNEL = 6;

const float ADC_REF_VOLTAGE = 5.0;
const int ADC_MAX = 1023;

// Actual voltage = Arduino ADC voltage × divider ratio.
// Example Rtop=220k and Rbottom=47k gives ratio 5.68.
const float PIEZO_DIVIDER_RATIO = 5.68;
const float CAP_DIVIDER_RATIO   = 5.68;

// Change this to your real capacitor value.
// 4700 uF = 0.0047 F
const float STORAGE_CAPACITOR_FARADS = 0.0047;

const float STEP_THRESHOLD_VOLTS = 1.20;
const unsigned long STEP_DEBOUNCE_MS = 250;
const unsigned long LED_ON_MS = 120;
const unsigned long STATUS_PRINT_MS = 1000;

float piezoPeak[6] = {0, 0, 0, 0, 0, 0};
unsigned long lastStepTime = 0;
unsigned long ledOffTime = 0;
unsigned long lastStatusPrint = 0;
unsigned long totalSteps = 0;

void setup() {
  Serial.begin(9600);

  pinMode(MUX_S0, OUTPUT);
  pinMode(MUX_S1, OUTPUT);
  pinMode(MUX_S2, OUTPUT);
  pinMode(STEP_LED, OUTPUT);
  digitalWrite(STEP_LED, LOW);

#if USE_LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Piezo Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
#endif

  Serial.println("===============================================");
  Serial.println("Piezo Tile Energy Monitor");
  Serial.println("6 Piezo Tiles + Capacitor Energy + Step Counter");
  Serial.println("===============================================");
  Serial.println("Use protection circuit before Arduino analog pins.");
  Serial.println();
}

void loop() {
  float piezoVoltage[6];
  float strongestVoltage = 0.0;
  byte strongestTile = 0;

  for (byte i = 0; i < 6; i++) {
    piezoVoltage[i] = readMuxVoltage(PIEZO_CHANNELS[i], PIEZO_DIVIDER_RATIO);

    if (piezoVoltage[i] > piezoPeak[i]) {
      piezoPeak[i] = piezoVoltage[i];
    }

    if (piezoVoltage[i] > strongestVoltage) {
      strongestVoltage = piezoVoltage[i];
      strongestTile = i;
    }
  }

  float capVoltage = readMuxVoltage(CAP_CHANNEL, CAP_DIVIDER_RATIO);
  float capEnergyJoules = calculateCapEnergy(capVoltage);

  unsigned long now = millis();

  if (strongestVoltage >= STEP_THRESHOLD_VOLTS && (now - lastStepTime) > STEP_DEBOUNCE_MS) {
    totalSteps++;
    lastStepTime = now;

    digitalWrite(STEP_LED, HIGH);
    ledOffTime = now + LED_ON_MS;

    printStepEvent(strongestTile, strongestVoltage, capVoltage, capEnergyJoules);
    updateLcd(strongestTile, strongestVoltage, capVoltage, capEnergyJoules);

    for (byte i = 0; i < 6; i++) {
      piezoPeak[i] = 0;
    }
  }

  if (ledOffTime > 0 && now >= ledOffTime) {
    digitalWrite(STEP_LED, LOW);
    ledOffTime = 0;
  }

  if (now - lastStatusPrint >= STATUS_PRINT_MS) {
    lastStatusPrint = now;
    printStatus(capVoltage, capEnergyJoules);
  }

  delay(5);
}

void selectMuxChannel(byte channel) {
  digitalWrite(MUX_S0, bitRead(channel, 0));
  digitalWrite(MUX_S1, bitRead(channel, 1));
  digitalWrite(MUX_S2, bitRead(channel, 2));
}

float readMuxVoltage(byte channel, float dividerRatio) {
  selectMuxChannel(channel);
  delayMicroseconds(300);

  analogRead(MUX_SIG);
  int raw = analogRead(MUX_SIG);

  float adcVoltage = (raw * ADC_REF_VOLTAGE) / ADC_MAX;
  return adcVoltage * dividerRatio;
}

float calculateCapEnergy(float voltage) {
  return 0.5 * STORAGE_CAPACITOR_FARADS * voltage * voltage;
}

void printStepEvent(byte strongestTile, float strongestVoltage, float capVoltage, float capEnergyJoules) {
  Serial.println();
  Serial.println("----------- STEP DETECTED -----------");
  Serial.print("Total steps: ");
  Serial.println(totalSteps);

  Serial.print("Strongest tile: Tile ");
  Serial.print(strongestTile + 1);
  Serial.print(" | Moment voltage: ");
  Serial.print(strongestVoltage, 2);
  Serial.println(" V");

  Serial.println("Peak voltage from each tile during this step:");
  for (byte i = 0; i < 6; i++) {
    Serial.print("Tile ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(piezoPeak[i], 2);
    Serial.println(" V");
  }

  Serial.print("Storage capacitor voltage: ");
  Serial.print(capVoltage, 2);
  Serial.println(" V");

  Serial.print("Energy stored in capacitor: ");
  Serial.print(capEnergyJoules, 6);
  Serial.println(" J");
  Serial.println("-------------------------------------");
}

void printStatus(float capVoltage, float capEnergyJoules) {
  Serial.print("Status | Steps: ");
  Serial.print(totalSteps);
  Serial.print(" | Capacitor: ");
  Serial.print(capVoltage, 2);
  Serial.print(" V | Energy: ");
  Serial.print(capEnergyJoules, 6);
  Serial.println(" J");
}

void updateLcd(byte strongestTile, float strongestVoltage, float capVoltage, float capEnergyJoules) {
#if USE_LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Steps:");
  lcd.print(totalSteps);
  lcd.print(" T");
  lcd.print(strongestTile + 1);
  lcd.print(":");
  lcd.print(strongestVoltage, 1);
  lcd.print("V");

  lcd.setCursor(0, 1);
  lcd.print("Cap:");
  lcd.print(capVoltage, 1);
  lcd.print("V ");
  lcd.print(capEnergyJoules, 3);
  lcd.print("J");
#endif
}
