
#ifndef _SKAA_UART_APP_
#define _SKAA_UART_APP_

#include <array>
#include <iostream>

#include "API_Consts.h"
#include "APIDefs.h"
#include "CircularBuffer.h"
#include "MalcUARTDevice.h"

#include "SkaaUARTCommon.h"


static std::array<SkaaUARTTransaction, 32> uart_buf = {{}};

class SkaaUARTApp {
public:
  SkaaUARTApp(IOHandlerProxy& io_proxy_) :
    uart("/dev/ttyS3"),
    io_proxy(io_proxy_)
  {}

  ~SkaaUARTApp() {}

  void Tick(void)
  {
    uint8_t num = uart.Collect(&uart_buf[0], uart_buf.size());

    for (uint8_t idx = 0; idx < num; idx++) {
      InterpretTransaction(uart_buf[idx]);
    }
  }

private:
  void InterpretTransaction(SkaaUARTTransaction& transaction)
  {
    switch (transaction.cmd) {
      case UARTCommand::REQ_RESPONSE: {
        InterpretSkaaAPI(transaction);
      } break;
      case UARTCommand::MALC_CMD_TO_MPU: {
        InterpretMalcCommand(transaction);
      } break;
      default: break;
    }
  }

  void InterpretSkaaAPI(SkaaUARTTransaction& transaction)
  {
    auto& payload = transaction.payload;
    IOHandlerProxy::CommandStructTy data = {
      static_cast<uint8_t>(transaction.cmd),
      static_cast<uint8_t>(transaction.len),
      std::vector<uint8_t>(payload.begin(), payload.end())
    };
    io_proxy.OnSkaaUART(data);
  }

  void InterpretMalcCommand(SkaaUARTTransaction& transaction)
  {
    auto& payload = transaction.payload;
    auto cmd = static_cast<MalcCommand>(payload[0]);
    auto malc_cmd_data = payload[1];

    IOHandlerProxy::CommandStructTy data = {
      static_cast<uint8_t>(transaction.cmd),
      static_cast<uint8_t>(transaction.len),
      std::vector<uint8_t>(payload.begin(), payload.end())
    };

    switch (cmd) {
      case MalcCommand::BUTTON_SHORT_PRESS: {
        io_proxy.Push(
          API::AccessType::EVENT,
          {API::Origin::SAGE, ""},
          {API::Destination::UI, ""},
          API::Category::UI,
          UI::APIIndex::BUTTON,
          std::vector<uint8_t>({
            malc_cmd_data,
            UI::ButtonPress::SHORT
          })
        );
      } break;
      case MalcCommand::BUTTON_LONG_PRESS: {
        io_proxy.Push(
          API::AccessType::EVENT,
          {API::Origin::SAGE, ""},
          {API::Destination::UI, ""},
          API::Category::UI,
          UI::APIIndex::BUTTON,
          {
            malc_cmd_data,
            UI::ButtonPress::LONG
          }
        );
      } break;
      case MalcCommand::KNOB_EVENT: {
        io_proxy.Push(
          API::AccessType::EVENT,
          {API::Origin::SAGE, ""},
          {API::Destination::UI, ""},
          API::Category::UI,
          UI::APIIndex::KNOB,
          {
            malc_cmd_data
          }
        );
      } break;
      case MalcCommand::STATUS_VBUS: {
        UpdateVoltageStatus(Power::Voltage::VBUS);
        NotifyVoltageStatus(Power::Voltage::VBUS);
      } break;
      case MalcCommand::STATUS_12V: {
        UpdateVoltageStatus(Power::Voltage::BATTERY, malc_cmd_data);
        NotifyVoltageStatus(Power::Voltage::BATTERY);
      } break;
      case MalcCommand::STATUS_AMP_FAULT: {
      } break;
      default: break;
    }
  }

  void UpdateVoltageStatus(uint8_t voltage_index, uint8_t new_value)
  {
    if (voltage_index >= voltage.size()) {
      return;
    }

    voltage[voltage_index] = new_value;
  }

  void SetSageMode(uint8_t new_mode)
  {
    switch (new_mode) {
      case SageMode::RX:
      case SageMode::TX: {
        uint8_t prev_mode = mode;
        mode = new_mode;
        RegIndex reg = (mode == SageMode::TX) ? RegIndex::gRES : RegIndex::nRES;
        uart.WriteSkaaApi(reg, 0xE0, &mode, 1);
      } break;
      default: break;
    }
  }

  void SetPowerEnable(uint8_t enable_index, bool enabled)
  {
    if (enable_index >= enable.size()) {
      return;
    }
    
    enable[enable_index] = enabled;

    uint8_t malc_cmd = 0x00;

    switch (enable_index) {
      case Power::Enable::PWR_EN:
        malc_cmd = (uint8_t)MalcCommand::SPH
        break;
      case Power::Enable::REM_EN:
        malc_cmd = (uint8_t)MalcCommand::SPH
        break;
    }

    SkaaUARTTransaction api;
      .cmd = UARTCommand::MALC_CMD_TO_X2,
      .len = 2,
      .payload
    };

    uart.WriteRaw(reg, 0xE0, &mode, 1);
  }

  void NotifyVoltageStatus(uint8_t voltage_index)
  {
    io_proxy.Push(
      API::AccessType::SET,
      {API::Origin::SAGE, ""},
      {API::Destination::ALL, ""},
      API::Category::POWER,
      Power::APIIndex::VOLTAGE_STATUS,
      {
        voltage_index,
        voltage[voltage_index]
      }
    );
  }


  void NotifySageMode(void)
  {
    io_proxy.Push(
      API::AccessType::SET,
      {API::Origin::SAGE, ""},
      {API::Destination::ALL, ""},
      API::Category::SKAA,
      Skaa::APIIndex::SAGE_MODE,
      {
        mode
      }
    );
  }

public:
  SkaaUART uart;
  IOHandlerProxy& io_proxy;

  std::array<bool, Power::Enable::NUM_ENABLES> enable;
  std::array<uint8_t, Power::Voltage::NUM_VOLTAGES> voltage;

  SageMode mode = SageMode::Uninitialized;
};


#endif // _SKAA_UART_PARSER_