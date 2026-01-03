/*
  Author: @SofiaLam
  Hardware:
  - The Arduino uses the I2C bus to communicate with a TCA9548A multiplexer.
  - The multiplexer allows multiple I2C devices with the same address
    (AS5600 encoders at address 0x36) to be connected on separate channels.
  - Each AS5600 encoder is connected to a different channel of the multiplexer.

  - The program selects one multiplexer channel at a time and reads the
    raw angular position data from the AS5600 encoder connected to that channel.
  - The raw angle value (0–4095) is converted into degrees (0–360°).

  - The calculated angle for each encoder is:
      • printed to the Serial Monitor for debugging and monitoring purposes

  - The program continuously loops through the multiplexer channels,
    updating the encoder angle readings once per second.
*/


#include <Wire.h>
#include <U8glib.h>

#define MUX_Address   0x70   //TCA9548A address
#define AS5600_ADDR   0x36   //AS5600 address

char tmp_string[16];  //  OLED
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_FAST);  // Fast I2C / TWI

// Choosing chanel to the TCA9548A
void tcaselect(uint8_t i2c_bus) {
  if (i2c_bus > 7) return;
  Wire.beginTransmission(MUX_Address);
  Wire.write(1 << i2c_bus);
  Wire.endTransmission(); 
}

//Reads RAW angle (0..4095) from AS5600 to the chosen chanel
uint16_t readAS5600() {
  // RAW_ANGLE (0x0C high, 0x0D low)
  Wire.beginTransmission(AS5600_ADDR);
  Wire.write(0x0C);
  Wire.endTransmission();

  Wire.requestFrom(AS5600_ADDR, 2);
  if (Wire.available() < 2) {
    return 0;  //in case of mistake
  }

  uint8_t highByte = Wire.read();
  uint8_t lowByte  = Wire.read();

  uint16_t raw = ((uint16_t)highByte << 8) | lowByte;
  raw &= 0x0FFF;   // 12 bits (0..4095)
  return raw;
}

float rawToDegrees(uint16_t raw) {
  return (float)raw * 360.0 / 4096.0;
}

void setup() {
  Serial.begin(9600);  // <--serial print
  Wire.begin();        // I2C start
  DisplayInit();       // Initialize the displays 
}

// Initialize the displays (κανάλια 0 και 1)
void DisplayInit() {
  for (int i = 0; i < 2; i++) {          // chanel 0 and 1
    tcaselect(i);                        // chose bus
    u8g.firstPage();
    do {
      u8g.begin();                       // Initialize display
    } while (u8g.nextPage());
  }
}

void loop() {
  // Διαβάζουμε και δείχνουμε τους 2 encoders, στα κανάλια 0 και 1
  for (int ch = 0; ch < 2; ch++) {
    tcaselect(ch);                 // διάλεξε κανάλι στον TCA9548A

    uint16_t raw = readAS5600();   // διάβασε encoder στο συγκεκριμένο κανάλι
    float deg = rawToDegrees(raw);

    // --- ΣΕΙΡΙΑΚΗ ΕΚΤΥΠΩΣΗ ---
    Serial.print("Channel ");
    Serial.print(ch);
    Serial.print(" -> RAW: ");
    Serial.print(raw);
    Serial.print("  |  Angle: ");
    Serial.print(deg, 1);   // 1 δεκαδικό
    Serial.println(" deg");

    // Μετατροπή σε string για OLED
    dtostrf(deg, 5, 1, tmp_string); // width 5, 1 δεκαδικό

    // --- OLED ΕΜΦΑΝΙΣΗ ---
    u8g.firstPage();
    do {
      u8g.setFont(u8g_font_ncenB10);

      // δείξε ποιο κανάλι / encoder
      u8g.drawStr(0, 13, "Encoder:");
      char chStr[4];
      itoa(ch, chStr, 10);
      u8g.drawStr(80, 13, chStr);

      // δείξε γωνία σε μοίρες
      u8g.setFont(u8g_font_ncenB18);
      u8g.drawStr(0, 40, tmp_string);
      u8g.setFont(u8g_font_ncenB10);
      u8g.drawStr(80, 40, "deg");
    } while (u8g.nextPage());

    delay(50);
  }

  delay(1000);  // για να μην "πνίγεται" το Serial Monitor
}
