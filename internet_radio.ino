#include <Arduino.h>
#include <WiFi.h>
#include <SPI.h>
#include <SD.h>
#include "AudioFileSourceICYStream.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2SNoDAC.h"
  
// WiFi Credentials
#ifndef STASSID
#define STASSID "Gay"
#define STAPSK  "ofuw2475"
#endif

const char* ssid = STASSID;
const char* password = STAPSK;
const char* URL = "http://kvbstreams.dyndns.org:8000/wkvi-am";

// I2S Pins for MAX98357A
#define I2S_DOUT_PIN 26  // DIN pin on MAX98357A
#define I2S_BCLK_PIN 27  // BCLK pin on MAX98357A
#define I2S_LRCK_PIN 14  // LRCLK pin on MAX98357A

// SD card SPI pins
#define SD_CS_PIN 5      // Chip select pin for SD card
#define SD_SCK_PIN 18    // Clock pin for SD card (SCK)
#define SD_MOSI_PIN 23   // Master Out Slave In (MOSI)
#define SD_MISO_PIN 19   // Master In Slave Out (MISO)

// Audio components
AudioGeneratorMP3 *mp3;
AudioFileSourceICYStream *icyStream;
AudioOutputI2SNoDAC *out;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Connecting to WiFi");

  // WiFi setup
  WiFi.disconnect();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);

  // WiFi connection with a timeout
  WiFi.begin(ssid, password);
  int max_attempts = 10;
  int attempt = 0;
  while (WiFi.status() != WL_CONNECTED && attempt < max_attempts) {
    Serial.println("...Connecting to WiFi");
    delay(1000);
    attempt++;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Failed to connect to WiFi. Restarting...");
    ESP.restart();
  } else {
    Serial.println("Connected to WiFi");
  }

  // Initialize SD card
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD Card initialization failed!");
    while (true);  // Stop if SD card initialization fails
  }
  Serial.println("SD Card initialized.");

  // Set up the audio stream from the URL
  audioLogger = &Serial;
  icyStream = new AudioFileSourceICYStream(URL);
  out = new AudioOutputI2SNoDAC();
  out->SetPinout(I2S_BCLK_PIN, I2S_LRCK_PIN, I2S_DOUT_PIN);

  // Initialize MP3 decoder
  mp3 = new AudioGeneratorMP3();
  mp3->begin(icyStream, out);
}

void loop() {
  if (mp3->isRunning()) {
    mp3->loop();
  } else {
    Serial.println("MP3 playback done");
    delay(1000);
  }
}