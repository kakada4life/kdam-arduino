/*
 * PS3Controller - test a wireless "PS3/PS2" game controller receiver
 * on a KRAB ESP32-S3 board.
 *
 * Wiring (receiver -> KRAB board), use the SPI1 header:
 *
 *   DAT  -> MISO   (data from receiver)  + 10k resistor from MISO to 3.3V
 *   CMD  -> MOSI   (commands to receiver)
 *   CS   -> CS     (also called ATT / SEL; "cd" on some receivers)
 *   CLK  -> SCLK
 *   VCC  -> 3.3V   (NOT 5V: the board's pins are 3.3 V only)
 *   GND  -> GND
 *
 * The receiver speaks the PS2 controller protocol. We drive the pins by hand
 * (bit-bang) because the protocol is slow and picky about timing.
 *
 * Open the Serial Monitor at 115200 baud. Press buttons and move the sticks.
 * The built-in LED is on while any button is held.
 *
 * Vibration:
 *   hold L2 -> small motor (fast buzz, only on or off)
 *   hold R2 -> big motor (strong rumble); push the right stick UP
 *              while holding R2 to make it stronger
 */
#include <Krab.h>

// ---- pins (KRAB names, so this also works on other KRAB boards) ----------
const uint8_t PIN_DAT = MISO;
const uint8_t PIN_CMD = MOSI;
const uint8_t PIN_CS  = CS;
const uint8_t PIN_CLK = SCLK;

// ---- timing (microseconds). Make CLK_HALF bigger if you get garbage ------
const uint16_t CLK_HALF   = 5;   // ~100 kHz clock, safe for wireless receivers
const uint16_t BYTE_GAP   = 16;  // pause between bytes
const uint16_t CS_SETTLE  = 16;  // pause after CS goes low

// ---- button names, in the order of the bits in the reply -----------------
const char *BUTTON_NAMES[16] = {
  "SELECT", "L3", "R3", "START", "UP", "RIGHT", "DOWN", "LEFT",
  "L2", "R2", "L1", "R1", "TRIANGLE", "CIRCLE", "CROSS", "SQUARE"
};

struct PadState {
  bool ok;           // got a valid reply
  uint8_t mode;      // 0x41 digital, 0x73 analog, 0x79 analog + pressure
  uint16_t buttons;  // bit = 1 while pressed (order: BUTTON_NAMES)
  uint8_t rx, ry, lx, ly;  // sticks, 0..255, ~128 in the middle
};

// Send one byte and read one byte at the same time. LSB first.
// CMD changes while CLK is low, DAT is read when CLK goes high.
uint8_t transferByte(uint8_t out) {
  uint8_t in = 0;
  for (uint8_t i = 0; i < 8; i++) {
    digitalWrite(PIN_CMD, (out >> i) & 1);
    digitalWrite(PIN_CLK, LOW);
    delayMicroseconds(CLK_HALF);
    digitalWrite(PIN_CLK, HIGH);
    if (digitalRead(PIN_DAT)) in |= (1 << i);
    delayMicroseconds(CLK_HALF);
  }
  digitalWrite(PIN_CMD, HIGH);
  delayMicroseconds(BYTE_GAP);
  return in;
}

// Send a whole packet; the reply goes into rx (same length).
void transferPacket(const uint8_t *tx, uint8_t *rx, uint8_t len) {
  digitalWrite(PIN_CS, LOW);
  delayMicroseconds(CS_SETTLE);
  for (uint8_t i = 0; i < len; i++) rx[i] = transferByte(tx[i]);
  digitalWrite(PIN_CS, HIGH);
  delayMicroseconds(CS_SETTLE);
}

// smallMotor: on / off. bigMotor: 0 = off, about 0x40..0xFF = weak..strong.
PadState readPad(bool smallMotor = false, uint8_t bigMotor = 0) {
  const uint8_t poll[9] = {0x01, 0x42, 0x00, (uint8_t)(smallMotor ? 0xFF : 0x00), bigMotor, 0, 0, 0, 0};
  uint8_t r[9];
  transferPacket(poll, r, 9);

  PadState s = {};
  s.mode = r[1];
  // A good reply has 0x5A in byte 2 and a known mode in byte 1.
  s.ok = (r[2] == 0x5A) && (r[1] == 0x41 || r[1] == 0x73 || r[1] == 0x79);
  if (!s.ok) return s;

  s.buttons = ~(r[3] | (r[4] << 8));  // controller sends 0 = pressed
  if (s.mode != 0x41) {
    s.rx = r[5]; s.ry = r[6]; s.lx = r[7]; s.ly = r[8];
  } else {
    s.rx = s.ry = s.lx = s.ly = 128;  // digital mode: no sticks
  }
  return s;
}

// Switch the controller to analog mode (sticks on), lock it there so the
// ANALOG button can't turn the sticks off, and turn on the vibration motors.
void setAnalogMode() {
  const uint8_t enterConfig[5] = {0x01, 0x43, 0x00, 0x01, 0x00};
  const uint8_t analogLock[9]  = {0x01, 0x44, 0x00, 0x01, 0x03, 0x00, 0x00, 0x00, 0x00};
  // Byte 3 of each poll drives the small motor, byte 4 the big motor.
  const uint8_t motorsOn[9]    = {0x01, 0x4D, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF};
  const uint8_t exitConfig[9]  = {0x01, 0x43, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
  uint8_t r[9];
  transferPacket(enterConfig, r, 5);
  transferPacket(analogLock, r, 9);
  transferPacket(motorsOn, r, 9);
  transferPacket(exitConfig, r, 9);
}

void printHex(const char *label, uint8_t v) {
  Serial.print(label);
  Serial.print("0x");
  if (v < 0x10) Serial.print('0');
  Serial.print(v, HEX);
}

void setup() {
  Serial.begin(115200);
  delay(1500);  // time to open the Serial Monitor
  Serial.println();
  Serial.print("PS3 receiver test on ");
  Serial.println(Krab.name());

  pinMode(PIN_DAT, INPUT_PULLUP);  // weak; add the 10k resistor too
  pinMode(PIN_CMD, OUTPUT);
  pinMode(PIN_CS, OUTPUT);
  pinMode(PIN_CLK, OUTPUT);
  digitalWrite(PIN_CMD, HIGH);
  digitalWrite(PIN_CS, HIGH);
  digitalWrite(PIN_CLK, HIGH);

  Serial.println("Waiting for the controller... turn it on and wait until its light stops blinking.");
}

void loop() {
  static bool connected = false;
  static uint16_t lastButtons = 0;
  static uint32_t lastStickPrint = 0;
  static uint32_t lastWarn = 0;

  static bool smallMotor = false;
  static uint8_t bigMotor = 0;

  PadState s = readPad(smallMotor, bigMotor);

  if (!s.ok) {
    smallMotor = false;
    bigMotor = 0;
    if (connected) Serial.println("Controller lost.");
    connected = false;
    Krab.led(false);
    if (millis() - lastWarn > 2000) {
      lastWarn = millis();
      printHex("No controller (reply mode ", s.mode);
      Serial.println("). Check wiring, 3.3V power and pairing.");
    }
    delay(50);
    return;
  }

  if (!connected) {
    connected = true;
    printHex("Controller found, mode ", s.mode);
    Serial.println(". Switching to analog mode...");
    setAnalogMode();
    delay(20);
    s = readPad();
    printHex("Now in mode ", s.mode);
    Serial.println(s.mode == 0x73 || s.mode == 0x79 ? " (analog, sticks on)" : " (still digital: press the ANALOG button)");
    lastButtons = s.buttons;
  }

  // Print every button that was pressed or released.
  uint16_t changed = s.buttons ^ lastButtons;
  for (uint8_t i = 0; i < 16; i++) {
    if (changed & (1 << i)) {
      Serial.print(BUTTON_NAMES[i]);
      Serial.println((s.buttons & (1 << i)) ? " pressed" : " released");
    }
  }
  lastButtons = s.buttons;

  Krab.led(s.buttons != 0);

  // Vibration for the next read. Bit 8 = L2, bit 9 = R2 (see BUTTON_NAMES).
  smallMotor = s.buttons & (1 << 8);
  if (s.buttons & (1 << 9)) {
    // Right stick middle (128) or lower -> 0x60; pushed fully up (0) -> 0xFF.
    uint8_t push = s.ry < 128 ? 128 - s.ry : 0;   // 0..128
    bigMotor = map(push, 0, 128, 0x60, 0xFF);
  } else {
    bigMotor = 0;
  }

  // Print the sticks 5 times per second.
  if (millis() - lastStickPrint > 200) {
    lastStickPrint = millis();
    char line[64];
    snprintf(line, sizeof(line), "Left X%4u Y%4u   Right X%4u Y%4u",
             s.lx, s.ly, s.rx, s.ry);
    Serial.println(line);
  }

  delay(20);  // ~50 reads per second
}
