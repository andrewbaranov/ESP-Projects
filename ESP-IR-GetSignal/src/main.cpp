#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>
// #include <Wire.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_SSD1306.h>
// #include <Fonts/FreeSans9pt7b.h>
// #include <FastLED.h>
// #include <NeoPixelBus.h>

#define LED_PIN 15   // встроенный светодиод на GPIO15
const int LED_ON = LOW;
const int LED_OFF = HIGH;

// Размеры дисплея
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define I2C_ADDRESS 0x3C

#define RECV_PIN 17   // пин, к которому подключён OUT TSOP4838  GPIO17
// #define BUZZER_PIN 33
// const int channel = 0;
// const int resolution = 8;

// const byte COUNT_NOTES = 39; // Колличество нот
//частоты ноты
// int frequences[COUNT_NOTES] = {
//   392, 392, 392, 311, 466, 392, 311, 466, 392,
//   587, 587, 587, 622, 466, 369, 311, 466, 392,
//   784, 392, 392, 784, 739, 698, 659, 622, 659,
//   415, 554, 523, 493, 466, 440, 466,
//   311, 369, 311, 466, 392
// };
// //длительность нот
// int durations[COUNT_NOTES] = {
//   350, 350, 350, 250, 100, 350, 250, 100, 700,
//   350, 350, 350, 250, 100, 350, 250, 100, 700,
//   350, 250, 100, 350, 250, 100, 100, 100, 450,
//   150, 350, 250, 100, 100, 100, 450,
//   150, 350, 250, 100, 750
// };

// Настройки светодиодного кольца
// #define NUM_LEDS 16      // Укажите количество светодиодов в вашем кольце
// #define DATA_PIN 34      // GPIO для подключения данных
// #define LED_TYPE WS2812  // Тип светодиодов
// #define COLOR_ORDER GRB  // Порядок цветов

// const uint16_t PixelCount = 16; // Количество светодиодов
// const uint8_t PixelPin = 25;    // GPIO pin

// Цвета для разных IR сигналов
// RgbColor COLOR_OFF(0, 0, 0);
// RgbColor COLOR_RED(100, 0, 0);
// RgbColor COLOR_GREEN(0, 100, 0);
// RgbColor COLOR_BLUE(0, 0, 100);
// RgbColor COLOR_WHITE(100, 100, 100);
// RgbColor COLOR_YELLOW(100, 100, 0);
// RgbColor COLOR_PURPLE(100, 0, 100);
// RgbColor COLOR_CYAN(0, 100, 100);

// Переменные для управления
// unsigned long ledTimeout = 0;
// bool ledsActive = false;
// RgbColor currentColor = COLOR_OFF;
// uint64_t lastIrCode = 0;

// Массив для управления светодиодами
// CRGB leds[NUM_LEDS];
// NeoPixelBus<NeoGrbFeature, Neo800KbpsMethod> strip(PixelCount, PixelPin);

// Объявление функции (прототип)
// void displayInit();
// void displayHelloWorld();
// void displayPrintIRCode(String protocol, String code);
// void blinkLedIfNeed(String protocol, String hex_code);
// void deactivateLeds();
// void activateLeds(RgbColor color);

// Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
IRrecv irrecv(RECV_PIN);
decode_results results;

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();  // запускаем приёмник
  Serial.println("IR receiver is ready...");

  // Инициализация I2C
  // Wire.begin();
  
  // Инициализация дисплея
  // if(!display.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS)) {
  //   Serial.println("SSD1306 allocation failed!");
  //   while(1);
  // }
  
  // Serial.println("SSD1306 initialized!");
  
  // Очистка и отображение приветствия
  // displayInit();
  // displayPrintIRCode("Waiting ...");

  // Инициализация FastLED
  // FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  // FastLED.setBrightness(100);  // Яркость от 0 до 255
  
  // // Включить все светодиоды зеленым цветом
  // fill_solid(leds, NUM_LEDS, CRGB::Green);
  // FastLED.show();

  // Инициализация светодиодного кольца
  // strip.Begin();
  // deactivateLeds();  // Выключить все светодиоды

  // ledcSetup(channel, 1000, resolution); // Частота 1kHz, разрешение 8 бит
  // ledcAttachPin(BUZZER_PIN, channel);
  // pinMode(BUZZER_PIN, OUTPUT);
  // tone(BUZZER_PIN, 2000); // Включаем тон

  // pinMode(12, OUTPUT);
  // pinMode(14, OUTPUT);
  // delay(1000);
}

void loop() {
//   //   tone(12, 2000); // Включаем тон
//   // delay(1000);
//   // tone(14, 4000); // Включаем тон
//   // delay(1000);
    
//   // // Выключаем
//   // noTone(12);
//   // noTone(14);
//   // delay(2000);
//   // return;
  // digitalWrite(12, HIGH);
  // digitalWrite(14, LOW);
  // // delayMicroseconds(250); // Для 4000 Гц
  // delay(2000);
  // digitalWrite(12, LOW);
  // digitalWrite(14, HIGH);
  // // delayMicroseconds(250);
  // delay(2000);
  // return;
// digitalWrite(BUZZER_PIN, HIGH);  // Постоянно открыт
//   с
//   digitalWrite(BUZZER_PIN, LOW);   // Постоянно закрыт
//   delay(2000);
//   return;

//   // for (int i = 0; i <= COUNT_NOTES; i++  ) { // Цикл от 0 до количества нот
//   //   tone(BUZZER_PIN, frequences[i], durations[i] * 2); // Включаем звук, определенной частоты
//   //   delay(durations[i] * 2);  // Дауза для заданой ноты
//   //   noTone(BUZZER_PIN); // Останавливаем звук
//   // }

//   for (int i = 0; i <= 40; i++  ) { // Цикл от 0 до количества нот
//     int freq = 400 + i*100;
//     Serial.print("Freq: ");
//     Serial.println(freq);
//     tone(BUZZER_PIN, freq, 500); // Включаем звук, определенной частоты
//     delay(500);  // Дауза для заданой ноты
//     noTone(BUZZER_PIN); // Останавливаем звук
//   }
//   return;

//   tone(BUZZER_PIN, 2000); // Включаем тон
//   delay(2000);
    
//   // Выключаем
//   noTone(BUZZER_PIN);
//   delay(2000);
//   // return;
//   // digitalWrite(BUZZER_PIN, HIGH);  // Постоянно открыт
//   // delay(2000);
//   // digitalWrite(BUZZER_PIN, LOW);   // Постоянно закрыт
//   // delay(2000);
//   return;
//     // Генерируем чистый тон 1200 Hz
//   ledcWriteTone(channel, 1200);
//   delay(1000);
  
//   // Выключаем
//   ledcWrite(channel, 0);
//   delay(1000);

    // Проверяем таймаут светодиодов
  // if (ledsActive && millis() > ledTimeout) {
  //     deactivateLeds();
  // }

  if (irrecv.decode(&results)) {
    // Выводим raw-данные
    Serial.println("----  Income data");
    Serial.printf("Raw data (%d):\n", results.rawlen);
    for (uint16_t i = 1; i < results.rawlen; i++) {
      unsigned int duration = results.rawbuf[i] * kRawTick; // kRawTick = 2.5 мкс
      Serial.printf("%u ", duration);
    }
    Serial.println();
    Serial.println("HEX code:");
    String hex_code_with_protocol = resultToHumanReadableBasic(&results);
    String hex_code = resultToHexidecimal(&results);
    String protocol = typeToString((&results)->decode_type, (&results)->repeat);
    Serial.println(hex_code_with_protocol); // Печатаем расшифровку
    // displayPrintIRCode(protocol, hex_code);

    // blinkLedIfNeed(protocol, hex_code);

    irrecv.resume(); // ждём следующий сигнал
  }

  // Serial.println(millis());

  // Небольшая задержка для стабильности
  delay(10);
}

// Функция для преобразования шестнадцатеричного символа в число
int hexCharToInt(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  } else if (c >= 'A' && c <= 'F') {
    return c - 'A' + 10;
  } else if (c >= 'a' && c <= 'f') {
    return c - 'a' + 10;
  }
  return 0; // Возвращаем 0 в случае ошибки
}

int getMilesTagPacketType(String hex_code)
{
  // 0 - short, 1 - long
  if (hex_code.length() >= 6) {
    return 1;
  }
  return 0;
}

int getMilesTagTeam(String hex_code)
{
  if (hex_code.length() < 2) {
    return 0; // Если строка слишком короткая
  }
  char secondChar = hex_code.charAt(hex_code.length() - 2);
  int value = hexCharToInt(secondChar);
  return value & 0b11; // Возвращаем только младшие 2 бита
}

// void blinkLedIfNeed(String protocol, String hex_code)
// {
//     if (protocol == "MILESTAG2" && getMilesTagPacketType(hex_code) == 0 && hex_code.length() > 1)
//     {
//       int team = getMilesTagTeam(hex_code);
//       RgbColor color = COLOR_OFF;
//       switch (team)
//       {
//         case 0: color = COLOR_RED; break;
//         case 1: color = COLOR_BLUE; break;
//         case 2: color = COLOR_YELLOW; break;
//         case 3: color = COLOR_GREEN; break;
//         default:
//           break;
//       }

//       if (color != COLOR_OFF)
//       {
//         activateLeds(color);
//         // Писк на 200 мс
//         tone(BUZZER_PIN, 100, 200);  // 2000 Гц, 200 миллисекунд
//       }
//     }
// }

// Функция отображения текста
// void displayPrintIRCode(String protocol, String code) {
//   display.clearDisplay();
  
//   // display.fillRect(0, 16, SCREEN_WIDTH, 16, SSD1306_BLACK);

//   display.setTextSize(2);
//   display.setTextColor(SSD1306_WHITE);
  
//   display.setCursor(0, 0);
//   display.println(protocol);

//   display.setCursor(0, 16);
//   display.println(code);

//   display.display();
// }


// Функция отображения текста
// void displayInit() {
//   display.clearDisplay();
  
//   display.setTextSize(1);
//   display.setTextColor(SSD1306_WHITE);
  
//   display.setCursor(0, 0);
//   display.println("IR receiver is ready");
//   display.display();
// }

// Функция для включения светодиодов на 1 секунду
// void activateLeds(RgbColor color) {
//     for (uint16_t i = 0; i < PixelCount; i++) {
//         strip.SetPixelColor(i, color);
//     }
//     strip.Show();
    
//     currentColor = color;
//     ledsActive = true;
//     ledTimeout = millis() + 1000;  // Таймаут 1 секунда
    
//     Serial.print("LEDs activated with color. Code: 0x");
//     Serial.println(lastIrCode, HEX);
// }

// Функция для выключения светодиодов
// void deactivateLeds() {
//     for (uint16_t i = 0; i < PixelCount; i++) {
//         strip.SetPixelColor(i, COLOR_OFF);
//     }
//     strip.Show();
    
//     ledsActive = false;
//     currentColor = COLOR_OFF;
//     noTone(BUZZER_PIN);  // Остановить писк
//     Serial.println("LEDs deactivated");
// }