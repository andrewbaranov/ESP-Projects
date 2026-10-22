//BLE
// #include <NimBLEDevice.h>
#include <Arduino.h>
#include "soc/gpio_sig_map.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "hal/ledc_types.h"

const int LEDC_CHANNEL = 0;    // Используем один канал
const int LEDC_CHANNEL2 = 1;   // Используем один канал
const int LEDC_TIMER = 0;      // Таймер 0
const int LEDC_FREQ = 3100;    // Частота 1 Гц
const int LEDC_RESOLUTION = 8; // Разрешение 8 бит
const int MAX_DUTY_CYCLE = (int)(pow(2, LEDC_RESOLUTION) - 1);

const int PIN_D5 = 26;
const int PIN_D6 = 27;
const int LED_BUILTIN = 2;

const int pwmPin = 26; // Пин подключения
ledc_channel_t pwmChannel = LEDC_CHANNEL_0;
ledc_channel_t pwmChannel1 = LEDC_CHANNEL_1;
ledc_timer_t pwmTimer = LEDC_TIMER_0;

// Частоты
const int freqMin = 2800; // Минимальная частота (Гц)
const int freqMax = 3200; // Максимальная частота (Гц)
const int freqStep = 10;  // Шаг изменения частоты (Гц)

int currentFreq = freqMin;

// BLE start
// static NimBLEAddress remoteDevice("2a:07:98:e9:bc:f9", BLE_ADDR_PUBLIC);
// NimBLEClient* pClient = nullptr;
// NimBLERemoteCharacteristic* pRemoteCharacteristic = nullptr;

// void notifyCallback(NimBLERemoteCharacteristic* pRemoteCharacteristic, uint8_t* pData, size_t length, bool isNotify) {
//   Serial.print("Notification received: ");
//   for (size_t i = 0; i < length; i++) {
//     Serial.printf("%02x ", pData[i]);
//   }
//   Serial.println();

//   // Здесь можно добавить обработку нажатия, основываясь на протоколе кнопки
// }

// bool connectToServer() {
//   pClient = NimBLEDevice::createClient();
//   Serial.println("Created client");

//   if (!pClient->connect(remoteDevice)) {
//     Serial.println("Failed to connect");
//     return false;
//   }
//   Serial.println("Connected to device");

//   NimBLERemoteService* pService = pClient->getService("1812"); // UUID HID сервиса (0x1812)
//   if (pService == nullptr) {
//     Serial.println("Failed to find HID service");
//     pClient->disconnect();
//     return false;
//   }

//   pRemoteCharacteristic = pService->getCharacteristic("2a4d"); // Report characteristic UUID для HID
//   if (pRemoteCharacteristic == nullptr) {
//     Serial.println("Failed to find report characteristic");
//     pClient->disconnect();
//     return false;
//   }

//   if (pRemoteCharacteristic->canNotify()) {
//     bool success = pRemoteCharacteristic->subscribe(true, notifyCallback);
//     Serial.println(success ? "Subscribed" : "Failed to subscribe");
//   }
//   return true;
// }
// BLE stop

void setup()
{
  Serial.begin(115200);
  // ESP.wdtDisable(); // Отключаем watchdog

  // pinMode(PIN_D5, OUTPUT);
  // pinMode(PIN_D6, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT); // Встроенный синий светодиод

  // Конфигурация таймера LEDC
  // Конфигурация таймера
  ledc_timer_config_t ledc_timer = {};
  ledc_timer.speed_mode = LEDC_LOW_SPEED_MODE;
  ledc_timer.timer_num = pwmTimer;
  ledc_timer.duty_resolution = LEDC_TIMER_8_BIT;
  ledc_timer.freq_hz = currentFreq;
  ledc_timer.clk_cfg = LEDC_AUTO_CLK;
  ledc_timer_config(&ledc_timer);

  // Конфигурация канала
  ledc_channel_config_t ledc_channel = {};
  ledc_channel.gpio_num = pwmPin;
  ledc_channel.speed_mode = LEDC_LOW_SPEED_MODE;
  ledc_channel.channel = pwmChannel;
  ledc_channel.intr_type = LEDC_INTR_DISABLE;
  ledc_channel.timer_sel = pwmTimer;
  ledc_channel.duty = 128; // 50%
  ledc_channel.hpoint = 0;
  ledc_channel_config(&ledc_channel);

  // Конфигурация канала
  ledc_channel = {};
  ledc_channel.gpio_num = 27;
  ledc_channel.speed_mode = LEDC_LOW_SPEED_MODE;
  ledc_channel.channel = pwmChannel1;
  ledc_channel.intr_type = LEDC_INTR_DISABLE;
  ledc_channel.timer_sel = pwmTimer;
  ledc_channel.duty = 128; // 50%
  ledc_channel.hpoint = 128;
  ledc_channel_config(&ledc_channel);

  // NimBLEDevice::init("");
  // delay(1000);

  // if (connectToServer()) {
  //   Serial.println("Connection and subscription successful");
  // } else {
  //   Serial.println("Failed to connect or subscribe");
  // }
}

void loop()
{
  // digitalWrite(LED_BUILTIN, LOW);
  // delay(1000);
  // digitalWrite(LED_BUILTIN, HIGH);
  // delay(1000);
  // return;


  Serial.print("Current Frequency: ");
  Serial.println(currentFreq);

  delay(100);

  currentFreq += freqStep;
  if (currentFreq > freqMax)
    currentFreq = freqMin;

  // Меняем частоту через низкоуровневый API
  ledc_set_freq(LEDC_LOW_SPEED_MODE, pwmTimer, currentFreq);
  return;

  // Меняем частоту на LEDC
  // ledcWriteTone(LEDC_CHANNEL, currentFreq);
  // ledc_set_freq(LEDC_LOW_SPEED_MODE, LEDC_TIMER_0, currentFreq); // 200 kHz
  // ledcWriteTone(LEDC_CHANNEL2, currentFreq);

  return;

  // ledcWrite(LEDC_CHANNEL, MAX_DUTY_CYCLE / 2);
  digitalWrite(LED_BUILTIN, LOW);
  // digitalWrite(PIN_D5, HIGH);
  delay(1000);
  digitalWrite(LED_BUILTIN, HIGH);
  // digitalWrite(PIN_D5, LOW);
  delay(1000);
  return;

  // tone(PIN_D5, 2000); // Включаем тон
  // tone(PIN_D6, 4000); // Включаем тон
  // delay(1000);

  // // Выключаем
  // noTone(PIN_D5);
  // noTone(PIN_D6);
  // delay(1000);
  // return;

  digitalWrite(PIN_D5, LOW);
  digitalWrite(PIN_D6, LOW);
  digitalWrite(LED_BUILTIN, HIGH);
  delayMicroseconds(50);

  digitalWrite(PIN_D5, HIGH);
  digitalWrite(PIN_D6, LOW);
  digitalWrite(LED_BUILTIN, LOW);
  delayMicroseconds(250); // Для 4000 Гц
  // delay(2000);

  digitalWrite(PIN_D5, LOW);
  digitalWrite(PIN_D6, LOW);
  digitalWrite(LED_BUILTIN, HIGH);
  // delay(10);
  delayMicroseconds(50);

  digitalWrite(PIN_D5, LOW);
  digitalWrite(PIN_D6, HIGH);
  digitalWrite(LED_BUILTIN, HIGH);
  delayMicroseconds(250); // Для 4000 Гц
  // delay(2000);
  return;

  //   //   tone(12, 2000); // Включаем тон
  //   // delay(1000);
  //   // tone(14, 4000); // Включаем тон
  //   // delay(1000);

  //   // // Выключаем
  //   // noTone(12);
  //   // noTone(14);
  //   // delay(2000);
  //   // return;
  digitalWrite(PIN_D5, HIGH);
  digitalWrite(PIN_D6, LOW);
  digitalWrite(LED_BUILTIN, LOW);
  // Serial.println("Turn on");
  // delayMicroseconds(250); // Для 4000 Гц
  delay(2000);
  digitalWrite(PIN_D5, LOW);
  digitalWrite(PIN_D6, HIGH);
  digitalWrite(LED_BUILTIN, HIGH); // ВЫКЛ
  // Serial.println("Turn off");
  // delayMicroseconds(250);
  delay(2000);
  return;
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
}
