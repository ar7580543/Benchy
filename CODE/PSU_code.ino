#include <Wire.h>
#include <Adafruit_MCP4725.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// pins from sheet 5 of my schematic
#define BUCK_EN_PIN   D1   // turns the variable buck on/off
#define PWR_SW_PIN    D2   // turns the 20v mosfet switch on/off
#define INA_ALERT_PIN D3   // goes low when current is too high
#define ENC_A_PIN     D6   // rotary encoder pin A
#define ENC_B_PIN     D7   // rotary encoder pin B
#define OUT_BTN_PIN   D8   // button to turn output on/off
#define ENC_SW_PIN    D10  // clicking the knob switches between V and A

// i2c addresses of the chips
#define DAC_ADDR  0x60
#define INA_ADDR  0x40
#define OLED_ADDR 0x3C

// feedback resistors from sheet 3 (change R9 to 20000.0 if you swap it to 20k)
const float V_FB = 0.596;
const float R7 = 100000.0;
const float R8 = 4120.0;
const float R9 = 22000.0;

// safe voltage and current limits
const float MIN_VOLTS = 2.8;
const float MAX_VOLTS = 17.5;
const float MIN_AMPS  = 0.1;
const float MAX_AMPS  = 3.0;

Adafruit_MCP4725 dac;
Adafruit_SH1106G display(128, 64, &Wire, -1);

// main variables
float targetVolts = 5.0;   // starts at 5v to be safe
float currentLimit = 1.0;  // starts at 1A limit
float realVolts = 0.0;
float realAmps = 0.0;

bool outputOn = false;
bool editingCurrent = false; // false = changing voltage, true = changing current limit
volatile bool ocpTripped = false; // becomes true if INA226 trips

// for reading the encoder and buttons
int lastEncA = HIGH;
unsigned long lastBtnTime = 0;
unsigned long lastScreenUpdate = 0;

// runs right away if INA226 pulls ALERT low on a short circuit
void IRAM_ATTR onOverCurrent() {
  digitalWrite(BUCK_EN_PIN, LOW);
  digitalWrite(PWR_SW_PIN, LOW);
  ocpTripped = true;
}

// helper to write 16 bits to an INA226 register
void writeINA(uint8_t reg, uint16_t val) {
  Wire.beginTransmission(INA_ADDR);
  Wire.write(reg);
  Wire.write(val >> 8);
  Wire.write(val & 0xFF);
  Wire.endTransmission();
}

// helper to read 16 bits from an INA226 register
uint16_t readINA(uint8_t reg) {
  Wire.beginTransmission(INA_ADDR);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(INA_ADDR, (uint8_t)2);
  uint16_t val = (Wire.read() << 8) | Wire.read();
  return val;
}

// sets up the INA226 and its over-current alert limit
void setupINA() {
  writeINA(0x00, 0x4327); // continuous reading with 4x averaging
  writeINA(0x06, 0x8000); // trigger ALERT pin if shunt voltage gets too high
  updateCurrentAlert();
}

// updates the INA226 alert threshold (10mOhm shunt -> 0.00025A per step)
void updateCurrentAlert() {
  uint16_t limitCounts = (uint16_t)(currentLimit / 0.00025);
  writeINA(0x07, limitCounts);
}

// calculates the DAC value and sends it to MCP4725
// higher DAC voltage makes the buck output go DOWN
void updateVoltage() {
  float vMax = V_FB * (1.0 + (R7 / R8) + (R7 / R9));
  float gain = R7 / R9;
  float vDac = (vMax - targetVolts) / gain;

  int dacCode = (int)((vDac / 3.3) * 4095.0);
  dacCode = constrain(dacCode, 0, 4095);

  dac.setVoltage(dacCode, false); // false so we dont wear out the eeprom
}

void turnOutputOn() {
  ocpTripped = false;
  updateVoltage();
  updateCurrentAlert();

  digitalWrite(PWR_SW_PIN, HIGH); // let 20v into the variable buck first
  delay(10);                      // wait a tiny bit for the caps to charge
  digitalWrite(BUCK_EN_PIN, HIGH);
  outputOn = true;
}

void turnOutputOff() {
  digitalWrite(BUCK_EN_PIN, LOW);
  digitalWrite(PWR_SW_PIN, LOW);
  outputOn = false;
}

void readSensors() {
  // bus voltage is 1.25mV per step
  uint16_t rawBus = readINA(0x02);
  realVolts = rawBus * 0.00125;

  // shunt voltage is 2.5uV per step, divided by 0.01 ohm = 0.00025A per step
  int16_t rawShunt = (int16_t)readINA(0x01);
  realAmps = rawShunt * 0.00025;
  if (realAmps < 0) realAmps = 0.0;

  // backup check in software just in case the interrupt missed it
  if (outputOn && realAmps > currentLimit) {
    turnOutputOff();
    ocpTripped = true;
  }
}

void checkEncoder() {
  int currentEncA = digitalRead(ENC_A_PIN);

  // detect when knob clicks one step
  if (lastEncA == HIGH && currentEncA == LOW) {
    bool turnedRight = (digitalRead(ENC_B_PIN) == HIGH);

    if (!editingCurrent) {
      targetVolts += turnedRight ? 0.1 : -0.1;
      targetVolts = constrain(targetVolts, MIN_VOLTS, MAX_VOLTS);
      updateVoltage();
    } else {
      currentLimit += turnedRight ? 0.1 : -0.1;
      currentLimit = constrain(currentLimit, MIN_AMPS, MAX_AMPS);
      updateCurrentAlert();
    }
  }
  lastEncA = currentEncA;
}

void checkButtons() {
  if (millis() - lastBtnTime < 250) return; // simple debounce

  // output on/off button (also resets OCP trip)
  if (digitalRead(OUT_BTN_PIN) == LOW) {
    lastBtnTime = millis();
    if (ocpTripped) {
      ocpTripped = false;
      turnOutputOff();
    } else if (outputOn) {
      turnOutputOff();
    } else {
      turnOutputOn();
    }
  }

  // encoder button switches between editing voltage and current limit
  if (digitalRead(ENC_SW_PIN) == LOW) {
    lastBtnTime = millis();
    editingCurrent = !editingCurrent;
  }
}

void drawScreen() {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  // top status bar
  display.setTextSize(1);
  display.setCursor(0, 0);
  if (ocpTripped) {
    display.print("STATUS: OCP TRIPPED!");
  } else if (outputOn) {
    display.print("STATUS: ON");
  } else {
    display.print("STATUS: OFF");
  }

  // live voltage and current in big text
  display.setTextSize(2);
  display.setCursor(0, 14);
  display.print(realVolts, 2);
  display.print("V");

  display.setCursor(0, 34);
  display.print(realAmps, 2);
  display.print("A");

  // bottom line shows setpoints and which one you are editing
  display.setTextSize(1);
  display.setCursor(0, 54);
  display.print(editingCurrent ? " SET:" : ">SET:");
  display.print(targetVolts, 1);
  display.print("V ");
  display.print(editingCurrent ? ">LIM:" : " LIM:");
  display.print(currentLimit, 1);
  display.print("A");

  display.display();
}

void setup() {
  // keep power off right away when esp32 boots so nothing blows up
  pinMode(BUCK_EN_PIN, OUTPUT);
  pinMode(PWR_SW_PIN, OUTPUT);
  turnOutputOff();

  pinMode(INA_ALERT_PIN, INPUT_PULLUP);
  pinMode(ENC_A_PIN, INPUT_PULLUP);
  pinMode(ENC_B_PIN, INPUT_PULLUP);
  pinMode(ENC_SW_PIN, INPUT_PULLUP);
  pinMode(OUT_BTN_PIN, INPUT_PULLUP);

  Wire.begin(D4, D5);
  dac.begin(DAC_ADDR);
  updateVoltage();
  setupINA();

  display.begin(OLED_ADDR, true);
  display.clearDisplay();
  display.display();

  attachInterrupt(digitalPinToInterrupt(INA_ALERT_PIN), onOverCurrent, FALLING);
  lastEncA = digitalRead(ENC_A_PIN);
}

void loop() {
  // sync output flag if the interrupt tripped
  if (ocpTripped && outputOn) {
    outputOn = false;
  }

  checkEncoder();
  checkButtons();

  // update readings and oled every 100ms so it stays smooth
  if (millis() - lastScreenUpdate >= 100) {
    lastScreenUpdate = millis();
    readSensors();
    drawScreen();
  }
}