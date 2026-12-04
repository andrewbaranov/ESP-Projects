#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "proton.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define I2C_ADDRESS 0x3C
#define RECV_PIN 17

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
IRrecv irrecv(RECV_PIN);
decode_results results;

void displayInit() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("IR receiver is ready");
  display.display();
}

void displayPrintIRCode(String protocol, String code) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(protocol);
  display.setCursor(0, 16);
  display.println(code);
  display.display();
}

void setup() {
  Serial.begin(115200);
  // USB остаётся открытым и без терминала. Иначе каждый printf ждёт, пока хост прочитает буфер.
  Serial.setTxTimeoutMs(0);
  irrecv.enableIRIn();
  Serial.println("IR receiver is ready...");

  Wire.begin(SDA, SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS)) {
    Serial.println("SSD1306 allocation failed!");
    while (1);
  }

  Serial.println("SSD1306 initialized!");
  displayInit();
}

void loop() {
  if (irrecv.decode(&results)) {
    Serial.println("----  Income data");
    Serial.printf("Raw data (%d):\n", results.rawlen);
    for (uint16_t i = 1; i < results.rawlen; i++) {
      unsigned int duration = results.rawbuf[i] * kRawTick;
      Serial.printf("%u ", duration);
    }
    Serial.println();
    Serial.println("HEX code:");

    ProtonFrame proton;
    if (decodeProton(results.rawbuf, results.rawlen, kRawTick, &proton)) {
      char code[12];
      snprintf(code, sizeof(code), "0x%06X", (unsigned)proton.code);
      Serial.printf("Protocol  : PROTON\nCode      : %s\nCRC       : 0x%02X\n", code, proton.crc);
      displayPrintIRCode("PROTON", code);
    } else {
      String hex_code_with_protocol = resultToHumanReadableBasic(&results);
      String hex_code = resultToHexidecimal(&results);
      String protocol = typeToString(results.decode_type, results.repeat);
      Serial.println(hex_code_with_protocol);
      displayPrintIRCode(protocol, hex_code);
    }

    irrecv.resume();
  }

  delay(10);
}
