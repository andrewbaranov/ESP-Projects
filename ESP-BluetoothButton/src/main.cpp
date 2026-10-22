#include <NimBLEDevice.h>

static NimBLEAddress remoteDevice("2a:07:98:e9:bc:f9", BLE_ADDR_PUBLIC);
NimBLEClient* pClient = nullptr;
NimBLERemoteCharacteristic* pRemoteCharacteristic = nullptr;

void notifyCallback(NimBLERemoteCharacteristic* pRemoteCharacteristic, uint8_t* pData, size_t length, bool isNotify) {
  Serial.print("Notification received: ");
  for (size_t i = 0; i < length; i++) {
    Serial.printf("%02x ", pData[i]);
  }
  Serial.println();

  // Здесь можно добавить обработку нажатия, основываясь на протоколе кнопки
}

bool connectToServer() {
  pClient = NimBLEDevice::createClient();
  Serial.println("Created client");

  if (!pClient->connect(remoteDevice)) {
    Serial.println("Failed to connect");
    return false;
  }
  Serial.println("Connected to device");

  NimBLERemoteService* pService = pClient->getService("1812"); // UUID HID сервиса (0x1812)
  if (pService == nullptr) {
    Serial.println("Failed to find HID service");
    pClient->disconnect();
    return false;
  }

  pRemoteCharacteristic = pService->getCharacteristic("2a4d"); // Report characteristic UUID для HID
  if (pRemoteCharacteristic == nullptr) {
    Serial.println("Failed to find report characteristic");
    pClient->disconnect();
    return false;
  }

  if (pRemoteCharacteristic->canNotify()) {
    bool success = pRemoteCharacteristic->subscribe(true, notifyCallback);
    Serial.println(success ? "Subscribed" : "Failed to subscribe");
  }
  return true;
}

void setup() {
  Serial.begin(115200);
  NimBLEDevice::init("");
  delay(1000);

  if (connectToServer()) {
    Serial.println("Connection and subscription successful");
  } else {
    Serial.println("Failed to connect or subscribe");
  }
}

void loop() {
  // Обработка происходит в notifyCallback()
  delay(1000);
}
