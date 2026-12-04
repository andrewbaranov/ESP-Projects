#include "proton.h"

static const uint16_t kQuantumUs = 180;
static const uint16_t kMaxRunQuanta = 20;
static const int kMaxBits = 39;

static uint8_t crc8Nrsc5(const uint8_t *data, int length) {
  uint8_t crc = 0xFF;
  for (int i = 0; i < length; i++) {
    crc ^= data[i];
    for (int bit = 0; bit < 8; bit++) {
      if (crc & 0x80) {
        crc = (uint8_t)((crc << 1) ^ 0x31);
      } else {
        crc <<= 1;
      }
    }
  }
  return crc;
}

static uint16_t quantaOf(uint32_t microseconds) {
  return (uint16_t)((microseconds + (kQuantumUs / 2)) / kQuantumUs);
}

bool decodeProton(const volatile uint16_t *rawbuf, uint16_t rawlen, uint16_t tickUs, ProtonFrame *out) {
  if (rawbuf == nullptr || out == nullptr || tickUs == 0 || rawlen < 2) {
    return false;
  }

  uint8_t bits[kMaxBits];
  int nbits = 0;
  const uint16_t lastIndex = rawlen - 1;

  for (uint16_t i = 1; i < rawlen; i++) {
    const bool isMark = ((i - 1) % 2) == 0;
    const uint32_t microseconds = (uint32_t)rawbuf[i] * tickUs;
    const uint16_t quanta = quantaOf(microseconds);

    if (!isMark && i == lastIndex && quanta > kMaxRunQuanta) {
      break;
    }
    if (quanta < 1 || quanta > kMaxRunQuanta) {
      return false;
    }
    if (nbits + quanta > kMaxBits) {
      return false;
    }
    for (uint16_t n = 0; n < quanta; n++) {
      bits[nbits++] = isMark ? 1 : 0;
    }
  }

  if (nbits != 38 && nbits != 39) {
    return false;
  }

  const uint8_t prefix[] = {1, 0, 1, 0, 1, 0};
  for (int i = 0; i < 6; i++) {
    if (bits[i] != prefix[i]) {
      return false;
    }
  }

  uint8_t bytes[4] = {0, 0, 0, 0};
  for (int byteIndex = 0; byteIndex < 4; byteIndex++) {
    uint8_t value = 0;
    for (int bit = 0; bit < 8; bit++) {
      if (bits[6 + byteIndex * 8 + bit]) {
        value |= (uint8_t)(1 << bit);
      }
    }
    bytes[byteIndex] = value;
  }

  const bool crcMsbClear = (bytes[3] & 0x80) == 0;
  if (nbits == 39) {
    if (bits[38] != 1 || !crcMsbClear) {
      return false;
    }
  } else if (crcMsbClear) {
    return false;
  }

  if (crc8Nrsc5(bytes, 3) != bytes[3]) {
    return false;
  }

  out->code = ((uint32_t)bytes[0] << 16) | ((uint32_t)bytes[1] << 8) | bytes[2];
  out->crc = bytes[3];
  return true;
}
