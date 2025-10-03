
#ifndef _SKAA_UART_APP_
#define _SKAA_UART_APP_

#include <array>
#include <iostream>

#include "API_Consts.h"
#include "APIDefs.h"
#include "CircularBuffer.h"
#include "MalcUARTDevice.h"
#include "MalcLog.h"

#include <nlohmann/json.hpp>

#include "SkaaUARTCommon.h"
#include "IPCHelpers.h"

using json = nlohmann::json;

static std::array<SkaaUARTTransaction, 32> uart_buf = {{}};

class SkaaUARTApp {
public:
  SkaaUARTApp(IOHandlerProxy& io_proxy_) :
    uart("/dev/ttyS3"),
    io_proxy(io_proxy_),
    ctx(1), 
    sock_disp_send(ctx, zmq::socket_type::push),
    sock_disp_recv(ctx, zmq::socket_type::pull)
  {
    malcLog(MALC_LOG_DEBUG, "Initializing SkaaUARTApp");
    sock_disp_send.connect(kTCPDispAddrSend);
    sock_disp_recv.bind(kTCPAddrRecv);

    usleep(2 * 1000000);
    uart.SendMalcCommand(MalcCommand::SET_EN, static_cast<uint8_t>(EnableIndex::AMP_EN), static_cast<uint8_t>(EnableStatus::ENABLE));

  }

  ~SkaaUARTApp() {}

  void Tick(void)
  {
    uint8_t num = uart.Collect(&uart_buf[0], uart_buf.size());

    for (uint8_t idx = 0; idx < num; idx++) {
      // malcLog(MALC_LOG_DEBUG, "Processing UART Transaction");
      InterpretTransaction(uart_buf[idx]);
    }

    std::string data;
    if (IPC::poll_and_process(sock_disp_recv, data, 0)) {
    const json j = json::parse(data);
    MalcAPI2 api;
    IPC::from_json(j, api);   

      switch (api.access_type) {
        case API::AccessType::GET: {
          if (api.category == API::Category::SKAA) {
            switch (api.index) {
              case Skaa::APIIndex::SAGE_MODE: {
                NotifySageMode();
              } break;
              case Skaa::APIIndex::SKAA_API: {
                RegIndex reg = static_cast<RegIndex>(api.payload[0]);
                uint8_t destination = api.payload[1];
                uart.RequestSkaaApi(reg, destination);
              } break;
            }
          }
        } break;
        case API::AccessType::SET: {
          if (api.category == API::Category::SKAA) {
            switch (api.index) {
              case Skaa::APIIndex::SAGE_MODE: {
                SetSageMode(static_cast<SageMode>(api.payload[0]));
              } break;
              case Skaa::APIIndex::SKAA_API: {
                RegIndex reg = static_cast<RegIndex>(api.payload[0]);
                uint8_t destination = api.payload[1];
                uart.WriteSkaaApi(reg, destination, &api.payload[2], 8);
              } break;
            }
          }
        } break;
      }
    }
  }

  void UpdateVoltageStatus(uint8_t voltage_index, uint8_t new_value)
  {
    if (voltage_index >= voltage.size()) {
      return;
    }

    voltage[voltage_index] = new_value;
  }

  void SetSageMode(SageMode new_mode)
  {
    if (new_mode == mode) {
      return;
    }

    mode = new_mode;

    switch (mode) {
      case SageMode::RX:
      case SageMode::TX: {
        // RegIndex reg = (mode == SageMode::TX) ? RegIndex::gRES : RegIndex::nRES;
        malcLog(MALC_LOG_DEBUG, "Setting Sage Mode -> mode: " + std::to_string((uint8_t)mode));
        uart.SendMalcCommand(MalcCommand::HANDLE_IMAGE, (uint8_t)0x71, (uint8_t)mode);
        usleep(2500000);
        uart.SendMalcCommand(MalcCommand::SET_EN, static_cast<uint8_t>(EnableIndex::AMP_EN), static_cast<uint8_t>(EnableStatus::ENABLE));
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

    SkaaUARTTransaction api {
      .cmd = UARTCommand::MALC_CMD_TO_X2,
      .len = 2
    };

    api.payload[0] = (uint8_t)MalcCommand::SET_EN;
    api.payload[1] = enabled;

    malcLog(MALC_LOG_DEBUG, "Sending Power Enable API -> enable_index: " + std::to_string(enable_index) + " enabled: " + std::to_string(enabled));
    uart.WriteRaw(api);
  }

  void NotifyVoltageStatus(uint8_t voltage_index)
  {
    malcLog(MALC_LOG_DEBUG, "Notifying Voltage Status -> voltage_index: " + std::to_string(voltage_index) + " value: " + std::to_string(voltage[voltage_index]));
    // try {
    //   io_proxy.Notify({
    //     API::AccessType::SET,
    //     {API::Origin::SAGE, ""},
    //     {API::Destination::ALL, ""},
    //     API::Category::POWER,
    //     Power::APIIndex::VOLTAGE_STATUS,
    //     {
    //       voltage_index,
    //       voltage[voltage_index]
    //     }
    //   });
    // } catch (const sdbus::Error& e) {
    //   malcLog(MALC_LOG_ERROR, e.what());
    // }
    IPC::send_api(MalcAPI2({
      API::AccessType::SET,
      {API::Origin::SAGE, ""},
      {API::Destination::ALL, ""},
      API::Category::POWER,
      Power::APIIndex::VOLTAGE_STATUS,
      {
        voltage_index,
        voltage[voltage_index]
      }
    }), sock_disp_send);
  }


  void NotifySageMode(void)
  {
    malcLog(MALC_LOG_DEBUG, "Notifying Sage Mode -> mode: " + std::to_string((uint8_t)mode));
    // try {
    //   io_proxy.Notify({
    //     API::AccessType::SET,
    //     {API::Origin::SAGE, ""},
    //     {API::Destination::ALL, ""},
    //     API::Category::SKAA,
    //     Skaa::APIIndex::SAGE_MODE,
    //     {
    //       (uint8_t)mode
    //     }
    //   });
    // } catch (const sdbus::Error& e) {
    //   malcLog(MALC_LOG_ERROR, e.what());
    // }
    IPC::send_api(MalcAPI2({
      API::AccessType::SET,
      {API::Origin::SAGE, ""},
      {API::Destination::ALL, ""},
      API::Category::SKAA,
      Skaa::APIIndex::SAGE_MODE,
      { static_cast<uint8_t>(mode) } 
    }), sock_disp_send);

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
    malcLog(MALC_LOG_DEBUG, "Interpreting SKAA API from UART -> cmd: " + std::to_string(static_cast<uint8_t>(transaction.cmd)) + " len: " + std::to_string(transaction.len));
    auto& payload = transaction.payload;

    // IOHandlerProxy::CommandStructTy data = {
    //   static_cast<uint8_t>(transaction.cmd),
    //   static_cast<uint8_t>(transaction.len),
    //   std::vector<uint8_t>(payload.begin(), payload.end())
    // };
    // try {
    //     io_proxy.Notify({
    //     API::AccessType::SET,
    //     {API::Origin::SAGE, ""},
    //     {API::Destination::DISPLAY, ""},
    //     API::Category::SKAA,
    //     Skaa::APIIndex::SKAA_API,
    //     std::vector<uint8_t>(payload.begin(), payload.end())
    //     });
    // } catch (const sdbus::Error& e) {
    //   malcLog(MALC_LOG_ERROR, e.what());
    // }
    IPC::send_api(MalcAPI2({
      API::AccessType::SET,
      {API::Origin::SAGE, ""},
      {API::Destination::DISPLAY, ""},
      API::Category::SKAA,
      Skaa::APIIndex::SKAA_API,
      std::vector<uint8_t>(payload.begin(), payload.end())
    }), sock_disp_send);

  }

  void InterpretMalcCommand(SkaaUARTTransaction& transaction)
  {
    malcLog(MALC_LOG_DEBUG, "Interpreting MALC Command from UART -> cmd: " + std::to_string(static_cast<uint8_t>(transaction.cmd)) + " len: " + std::to_string(transaction.len));
    auto& payload = transaction.payload;
    auto cmd = static_cast<MalcCommand>(payload[0]);
    auto data0 = payload[1];
    auto data1 = payload[2];

    IOHandlerProxy::CommandStructTy data = {
      static_cast<uint8_t>(transaction.cmd),
      static_cast<uint8_t>(transaction.len),
      std::vector<uint8_t>(payload.begin(), payload.end())
    };

    switch (cmd) {
      case MalcCommand::BUTTON_PRESS: {
        if (data0 == Display::ButtonIndex::POWER && data1 == Display::ButtonPress::LONG) {
            uart.SendMalcCommand(MalcCommand::SET_EN, static_cast<uint8_t>(EnableIndex::AMP_EN), static_cast<uint8_t>(EnableStatus::DISABLE));
            uart.SendMalcCommand(MalcCommand::SET_EN, static_cast<uint8_t>(EnableIndex::SPH_ASSERT), static_cast<uint8_t>(EnableStatus::DISABLE)); // Power off MPU
        }
        // try {
        //     io_proxy.Notify({
        //     API::AccessType::EVENT,
        //     {API::Origin::SAGE, ""},
        //     {API::Destination::DISPLAY, ""},
        //     API::Category::DISPLAY,
        //     Display::APIIndex::BUTTON,
        //     std::vector<uint8_t>({
        //         data0,
        //         data1
        //     })
        //     });
        // } catch (const sdbus::Error& e) {
        //   malcLog(MALC_LOG_ERROR, e.what());
        // }
        IPC::send_api(MalcAPI2({
          API::AccessType::EVENT,
          {API::Origin::SAGE, ""},
          {API::Destination::DISPLAY, ""},
          API::Category::DISPLAY,
          Display::APIIndex::BUTTON,
          {
            data0,
            data1
          }
        }), sock_disp_send);

      } break;
      case MalcCommand::KNOB_EVENT: {
        // try {
        //   io_proxy.Notify({
        //     API::AccessType::EVENT,
        //     {API::Origin::SAGE, ""},
        //     {API::Destination::DISPLAY, ""},
        //     API::Category::DISPLAY,
        //     Display::APIIndex::KNOB,
        //     {
        //       data0
        //     }
        //   });
        // } catch (const sdbus::Error& e) {
        //   malcLog(MALC_LOG_ERROR, e.what());
        // }
        IPC::send_api(MalcAPI2({
          API::AccessType::EVENT,
          {API::Origin::SAGE, ""},
          {API::Destination::DISPLAY, ""},
          API::Category::DISPLAY,
          Display::APIIndex::KNOB,
          { data0 }
        }), sock_disp_send);
      } break;
      case MalcCommand::STATUS_VOLTAGE: {
        uint8_t voltage_idx = data0;
        uint8_t voltage_status = data1;
        UpdateVoltageStatus(voltage_idx, voltage_status);
        NotifyVoltageStatus(voltage_idx);
      } break;
      case MalcCommand::STATUS_AMP_FAULT: {
      } break;
      default: break;
    }
  }

public:
  SkaaUART uart;
  IOHandlerProxy& io_proxy;

  zmq::context_t ctx;
  zmq::socket_t sock_disp_send;
  zmq::socket_t sock_disp_recv;

  std::array<bool, Power::Enable::NUM_ENABLES> enable;
  std::array<uint8_t, Power::Voltage::NUM_VOLTAGES> voltage;

  SageMode mode = SageMode::Uninitialized;
};


#endif // _SKAA_UART_PARSER_