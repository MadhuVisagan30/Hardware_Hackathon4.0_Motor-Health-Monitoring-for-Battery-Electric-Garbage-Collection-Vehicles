#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <driver/i2s.h>
#include <math.h>

// ================= PIN DEFINITIONS =================

// TB6612FNG
#define PWMA 18
#define AIN1 16
#define AIN2 17
#define STBY 10

// Sensors
#define ACS_PIN 6
#define TEMP_PIN 7

// I2C
#define SDA_PIN 4
#define SCL_PIN 5

// ICS43434
#define I2S_BCLK 35
#define I2S_WS   36
#define I2S_DOUT 37

// ================= OLED =================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);

// ================= TEMPERATURE =================

OneWire oneWire(TEMP_PIN);
DallasTemperature tempSensor(&oneWire);

float temperatureC = 0;

// ================= MPU6050 =================

#define MPU_ADDR 0x68

float vibrationRMS = 0;

// ================= ACS712 =================

// 5A ACS712 sensitivity = 185mV/A
// External 10k/10k divider halves the output voltage.

const float ACS_SENSITIVITY = 0.185;
const float DIVIDER_FACTOR = 2.0;

float zeroVoltage = 1.25;
float motorCurrent = 0;

// ================= SOUND =================

float soundDB = -90.0;

// ================= MOTOR =================

const int MOTOR_PWM = 220;

// =================================================
// MOTOR CONTROL
// =================================================

void motorStart() {

  digitalWrite(STBY, HIGH);

  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  analogWrite(PWMA, MOTOR_PWM);
}

void motorStop() {

  analogWrite(PWMA, 0);

  digitalWrite(STBY, LOW);
}

// =================================================
// MPU6050 REGISTER FUNCTIONS
// =================================================

void writeMPU(byte reg, byte data) {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(data);
  Wire.endTransmission();
}

bool readMPUData(int16_t &ax, int16_t &ay, int16_t &az) {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom((uint8_t)MPU_ADDR,
                       (size_t)6,
                       (bool)true) != 6) {
    return false;
  }

  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  az = (Wire.read() << 8) | Wire.read();

  return true;
}

// =================================================
// VIBRATION MEASUREMENT
// =================================================

void readVibration() {

  const int samples = 100;

  float sum = 0;
  float sumSquares = 0;

  for (int i = 0; i < samples; i++) {

    int16_t ax, ay, az;

    if (readMPUData(ax, ay, az)) {

      float x = ax / 8192.0;
      float y = ay / 8192.0;
      float z = az / 8192.0;

      float magnitude = sqrt(
        x * x + y * y + z * z
      );

      sum += magnitude;
      sumSquares += magnitude * magnitude;
    }

    delay(5);
  }

  float mean = sum / samples;

  float variance =
    (sumSquares / samples) - (mean * mean);

  if (variance < 0) variance = 0;

  vibrationRMS = sqrt(variance);
}

// =================================================
// ACS712 CALIBRATION
// =================================================

void calibrateCurrentSensor() {

  motorStop();
  delay(500);

  long total = 0;

  for (int i = 0; i < 500; i++) {

    total += analogReadMilliVolts(ACS_PIN);

    delay(2);
  }

  zeroVoltage = (total / 500.0) / 1000.0;

  Serial.print("ACS712 Zero Voltage: ");
  Serial.println(zeroVoltage, 3);
}

// =================================================
// CURRENT MEASUREMENT
// =================================================

void readCurrent() {

  const int samples = 200;

  float sumSquares = 0;

  for (int i = 0; i < samples; i++) {

    float voltage =
      analogReadMilliVolts(ACS_PIN) / 1000.0;

    float current =
      (voltage - zeroVoltage) *
      DIVIDER_FACTOR / ACS_SENSITIVITY;

    sumSquares += current * current;

    delayMicroseconds(500);
  }

  motorCurrent = sqrt(sumSquares / samples);
}

// =================================================
// DS18B20 TEMPERATURE
// =================================================

void readTemperature() {

  tempSensor.requestTemperatures();

  temperatureC = tempSensor.getTempCByIndex(0);
}

// =================================================
// ICS43434 I2S SETUP
// =================================================

void setupMicrophone() {

  i2s_config_t config = {};

  config.mode = (i2s_mode_t)(
    I2S_MODE_MASTER | I2S_MODE_RX
  );

  config.sample_rate = 16000;

  config.bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT;

  config.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;

  config.communication_format =
    I2S_COMM_FORMAT_STAND_I2S;

  config.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;

  config.dma_buf_count = 4;
  config.dma_buf_len = 256;

  config.use_apll = false;
  config.tx_desc_auto_clear = false;
  config.fixed_mclk = 0;

  i2s_pin_config_t pins = {};

  pins.bck_io_num = I2S_BCLK;
  pins.ws_io_num = I2S_WS;
  pins.data_out_num = I2S_PIN_NO_CHANGE;
  pins.data_in_num = I2S_DOUT;

  esp_err_t result = i2s_driver_install(
    I2S_NUM_0, &config, 0, NULL
  );

  if (result != ESP_OK) {
    Serial.println("I2S driver installation failed!");
    return;
  }

  result = i2s_set_pin(I2S_NUM_0, &pins);

  if (result != ESP_OK) {
    Serial.println("I2S pin configuration failed!");
    return;
  }

  i2s_zero_dma_buffer(I2S_NUM_0);
}

// =================================================
// SOUND MEASUREMENT
// =================================================

void readSound() {

  const int samples = 512;

  int32_t audioBuffer[samples];

  size_t bytesRead = 0;

  esp_err_t result = i2s_read(
    I2S_NUM_0,
    audioBuffer,
    sizeof(audioBuffer),
    &bytesRead,
    portMAX_DELAY
  );

  if (result != ESP_OK || bytesRead == 0) {
    soundDB = -90;
    return;
  }

  int count = bytesRead / sizeof(int32_t);

  double sumSquares = 0;

  for (int i = 0; i < count; i++) {

    // ICS43434 provides 24-bit audio in 32-bit words.
    int32_t sample = audioBuffer[i] >> 8;

    float normalized = sample / 8388608.0;

    sumSquares += normalized * normalized;
  }

  float rms = sqrt(sumSquares / count);

  if (rms > 0.000001) {
    soundDB = 20.0 * log10(rms);
  }
  else {
    soundDB = -90.0;
  }
}

// =================================================
// OLED DISPLAY
// =================================================

void updateDisplay() {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("EV MOTOR MONITOR");

  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display.setCursor(0, 14);
  display.print("Temp : ");
  display.print(temperatureC, 1);
  display.println(" C");

  display.setCursor(0, 26);
  display.print("Sound: ");
  display.print(soundDB, 1);
  display.println(" dBFS");

  display.setCursor(0, 38);
  display.print("Vib  : ");
  display.print(vibrationRMS, 4);
  display.println(" g");

  display.setCursor(0, 50);
  display.print("Current: ");
  display.print(motorCurrent, 3);
  display.println(" A");

  display.display();
}

// =================================================
// SETUP
// =================================================

void setup() {

  Serial.begin(115200);

  // Motor driver pins
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(STBY, OUTPUT);

  motorStop();

  // ADC
  analogReadResolution(12);
  analogSetPinAttenuation(ACS_PIN, ADC_11db);

  // I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // OLED
  if (!display.begin(
        SSD1306_SWITCHCAPVCC, OLED_ADDR
      )) {

    Serial.println("OLED initialization failed!");
    while (true) delay(100);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Initializing...");
  display.display();

  // Temperature sensor
  tempSensor.begin();
  tempSensor.setResolution(10);
  tempSensor.setWaitForConversion(true);

  // MPU6050
  writeMPU(0x6B, 0x00);  // Wake up
  writeMPU(0x1C, 0x08);  // +/-4g
  writeMPU(0x1B, 0x00);  // +/-250 dps

  // Microphone
  setupMicrophone();

  // Current sensor calibration
  calibrateCurrentSensor();

  Serial.println("All sensors initialized.");

  // Start motor after calibration
  motorStart();

  delay(500);
}

// =================================================
// MAIN LOOP
// =================================================

void loop() {

  readTemperature();

  readVibration();

  readCurrent();

  readSound();

  updateDisplay();

  // Serial monitor output

  Serial.println("\n========== MOTOR HEALTH ==========");

  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.println(" C");

  Serial.print("Acoustic: ");
  Serial.print(soundDB);
  Serial.println(" dBFS");

  Serial.print("Vibration RMS: ");
  Serial.print(vibrationRMS, 5);
  Serial.println(" g");

  Serial.print("Current: ");
  Serial.print(motorCurrent, 3);
  Serial.println(" A");

  Serial.println("==================================");

  delay(200);
}
