
#ifndef _SKAA_UART_COMMON_
#define _SKAA_UART_COMMON_

enum class MalcCommand : uint16_t {
  // APIs X2 -> T113i
  BUTTON_SHORT_PRESS = 0x00,
  BUTTON_LONG_PRESS,
  STATUS_VBUS,
  STATUS_12V,
  STATUS_AMP_FAULT,

  // APIs T113i -> X2
  SPH = 0x80,
  REM_EN,
  AMP_EN
};


#endif // _SKAA_UART_COMMON_