
#ifndef _SKAA_UART_COMMON_
#define _SKAA_UART_COMMON_

#include <cstdint>

#include "APIDefs.h"

enum class SageMode : uint8_t {
  RX = 0,
  TX = 1,
  Uninitialized = 2
};

enum class MalcCommand : uint8_t {
  // APIs X2 -> T113i
  BUTTON_SHORT_PRESS = 0x00,
  BUTTON_LONG_PRESS,
  STATUS_VBUS,
  STATUS_12V,
  STATUS_AMP_FAULT,
  KNOB_EVENT,

  // APIs T113i -> X2
  SPH = 0x80,
  REM_EN,
  AMP_EN
};

enum class UARTState : uint8_t {
  IDLE = 0,
  REQ_RESPONSE,
  MALC_CMD,
  ACK,
  NACK
};

enum class UARTCommand : uint8_t {
  READ = 0x50,
  WRITE = 0x51,
  REQ_RESPONSE = 0x52,
  ACK = 0x53,
  NACK = 0x54,
  MALC_CMD_TO_MPU = 0x55,
  MALC_CMD_TO_X2 = 0x56
};

static const uint8_t kMaxPayloadLen = 16;

struct SkaaUARTTransaction {
  UARTCommand cmd;
  uint8_t len;
  std::array<uint8_t, kMaxPayloadLen> payload;
};



#endif // _SKAA_UART_COMMON_