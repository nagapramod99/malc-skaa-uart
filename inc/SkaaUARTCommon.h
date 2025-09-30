
#ifndef _SKAA_UART_COMMON_
#define _SKAA_UART_COMMON_

#include <cstdint>

#include "APIDefs.h"

enum class ButtonNumber : uint8_t {
  F1 = 0,
  F2 = 1,
  F3 = 2,
  F4 = 3,
  F5 = 4,
  POWER_BUTTON = 5,
  KNOB_BUTTON = 6,
  NONE = 0xFF
};

enum class ButtonPress : uint8_t {
  SHORT = 0,
  LONG = 1,
  NONE = 0xFF
};

enum class KnobEvent : uint8_t {
  DOWN = 0,
  UP = 1,
  NONE = 0xFF
};

enum class SageMode : uint8_t {
  RX = 0,
  TX = 1,
  Uninitialized = 2
};

enum class MalcCommand : uint8_t {
  // APIs X2 -> T113i
  BUTTON_PRESS = 0x00,
  KNOB_EVENT,
  STATUS_VOLTAGE,
  STATUS_AMP_FAULT,

  // APIs T113i -> X2
  SET_EN = 0x80,
  GET_EN = 0x81,
  HANDLE_IMAGE = 0x82
};

enum class UARTState : uint8_t {
  IDLE = 0,
  REQ_RESPONSE,
  MALC_CMD,
  ACK,
  NACK
};

enum class EnableIndex : uint8_t {
  PWR_EN = 0,
  VBUS_EN = 1,
  REM_EN = 2,
  ANT_EN = 3,
  AMF_EN = 4,
  SXD_EN = 5,
  NMEA_EN = 6,
  LED_EN = 7,
  AMP_STBY = 8,
  SPH_ASSERT = 9,
  AMP_EN = 10
};

enum class EnableStatus : uint8_t {
  ENABLE = 1,
  DISABLE = 0
};

enum class ImageCommand : uint8_t {
  GET_IMAGE = 0x70,
  RUN_IMAGE = 0x71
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