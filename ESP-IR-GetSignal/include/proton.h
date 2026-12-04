#pragma once

#include <stdint.h>

struct ProtonFrame {
  uint32_t code;  // три байта данных, для красного 1 это 0x000101
  uint8_t crc;    // для красного 1 это 0x8E
};

// rawbuf[0] — пауза до кадра, с индекса 1 идут импульс и пауза.
// tickUs — длительность одного тика буфера в микросекундах.
bool decodeProton(const volatile uint16_t *rawbuf, uint16_t rawlen, uint16_t tickUs, ProtonFrame *out);
