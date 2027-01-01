/*
  BenchMonitor - USB-powered tabletop motion display, Arduino UNO R4 Minima.
  Adafruit #3886 MPU-6050 and #326 128x64 SSD1306 (STEMMA QT, I2C).
  Both VIN to 5V, GND to GND, SDA/Data to A4, SCL/Clk to A5.
  Only these 5V-compatible breakouts are assumed. See Wiring.svg.

  Install Adafruit MPU6050 and Adafruit SSD1306 with dependencies.
  Serial Monitor: 115200 baud. No computer connection needed after upload.
*/
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

Adafruit_MPU6050 sensor;
Adafruit_SSD1306 screen(128, 64, &Wire, -1);
uint8_t screenAddress = 0;
uint8_t sensorAddress = 0;
bool screenReady = false;

bool responds(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

uint8_t findDevice(uint8_t first, uint8_t second) {
  if (responds(first)) return first;
  return responds(second) ? second : 0;
}

// Repeating serial messages allow time to open the monitor after reset.
void stopWithMessage(const char *message) {
  if (screenReady && responds(screenAddress)) {
    screen.clearDisplay();
    screen.setCursor(0, 0);
    screen.println("BENCH MONITOR");
    screen.println();
    screen.println(message);
    screen.println("Unplug USB.");
    screen.println("Check wiring.");
    screen.println("Power up again.");
    screen.display();
  }
  for (;;) {
    Serial.println(message);
    Serial.println("Unplug USB, check the wiring, then power up again.");
    delay(2000);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  delay(250);
  screenAddress = findDevice(0x3C, 0x3D);
  sensorAddress = findDevice(0x68, 0x69);

  if (screenAddress == 0) stopWithMessage("OLED not found");
  // Auto-reset OLED. Wire is already running.
  if (!screen.begin(SSD1306_SWITCHCAPVCC, screenAddress, false, false)) {
    stopWithMessage("OLED init failed");
  }
  screenReady = true;
  screen.setTextSize(1);
  screen.setTextColor(SSD1306_WHITE);
  screen.setTextWrap(false);
  screen.clearDisplay();
  screen.setCursor(0, 0);
  screen.println("BENCH MONITOR");
  screen.println("Checking MPU-6050...");
  screen.display();

  if (sensorAddress == 0) stopWithMessage("MPU-6050 not found");
  if (!sensor.begin(sensorAddress, &Wire)) stopWithMessage("MPU-6050 init failed");
  sensor.setAccelerometerRange(MPU6050_RANGE_2_G);
  sensor.setGyroRange(MPU6050_RANGE_250_DEG);
  sensor.setFilterBandwidth(MPU6050_BAND_21_HZ);

  screen.setCursor(0, 24);
  screen.print("OLED  0x");
  screen.println(screenAddress, HEX);
  screen.print("MPU   0x");
  screen.println(sensorAddress, HEX);
  screen.println("Ready");
  screen.display();
  delay(1500);
}

// Text size 1 has 6-pixel columns and 8-pixel rows.
void axisRow(int y, char name, float acceleration, float degreesPerSecond) {
  screen.setCursor(0, y);
  screen.print(name);
  screen.setCursor(18, y);
  screen.print(acceleration, 2);
  screen.setCursor(77, y);
  screen.print(degreesPerSecond, 1);
}

void loop() {
  if (!responds(screenAddress)) {
    screenReady = false;
    stopWithMessage("OLED disconnected");
  }
  if (!responds(sensorAddress)) stopWithMessage("MPU disconnected");

  sensors_event_t a, g, temp;
  if (!sensor.getEvent(&a, &g, &temp)) stopWithMessage("Read failed");
  const float x = a.acceleration.x;
  const float y = a.acceleration.y;
  const float z = a.acceleration.z;
  const float magnitude = sqrtf(x*x + y*y + z*z);
  // Static inclination of the sensor's +Z axis relative to upright.
  // Translation can bias this value even when the magnitude is near 1 g.
  const bool plausible = fabsf(magnitude - 9.80665f) < 0.8f;
  const float tilt = atan2f(sqrtf(x*x + y*y), z) * RAD_TO_DEG;

  screen.clearDisplay();
  screen.setCursor(0, 0);
  screen.print("   m/s^2     deg/s");
  screen.drawFastHLine(0, 9, 128, SSD1306_WHITE);
  axisRow(12, 'X', x, g.gyro.x * RAD_TO_DEG);
  axisRow(22, 'Y', y, g.gyro.y * RAD_TO_DEG);
  axisRow(32, 'Z', z, g.gyro.z * RAD_TO_DEG);
  screen.drawFastHLine(0, 41, 128, SSD1306_WHITE);
  screen.setCursor(0, 44);
  screen.print("Tilt  ");
  if (plausible) {
    screen.print(tilt, 1);
    screen.print(" deg");
  } else {
    screen.print("hold still");
  }
  screen.setCursor(0, 55);
  screen.print("Chip  ");
  screen.print(temp.temperature, 1);
  screen.print(" C");
  screen.display();

  Serial.print("MPU 0x"); Serial.print(sensorAddress, HEX);
  Serial.print(" OLED 0x"); Serial.print(screenAddress, HEX);
  Serial.print(" | m/s^2 XYZ: ");
  Serial.print(x, 2); Serial.print(' ');
  Serial.print(y, 2); Serial.print(' ');
  Serial.print(z, 2);
  Serial.print(" | deg/s XYZ: ");
  Serial.print(g.gyro.x * RAD_TO_DEG, 1); Serial.print(' ');
  Serial.print(g.gyro.y * RAD_TO_DEG, 1); Serial.print(' ');
  Serial.print(g.gyro.z * RAD_TO_DEG, 1);
  Serial.print(" | tilt deg: ");
  if (plausible) Serial.print(tilt, 1);
  else Serial.print("hold still");
  Serial.print(" | chip C: "); Serial.println(temp.temperature, 1);
  delay(150);
}
