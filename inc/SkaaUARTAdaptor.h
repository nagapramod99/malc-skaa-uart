#ifndef SKAA_UART_ADAPTOR_
#define SKAA_UART_ADAPTOR_

#include <iostream>
#include <memory>
#include <sdbus-c++/sdbus-c++.h>

#include "MalcAPI.h"
#include "skaa-uart-adaptor.h"

#include "SkaaUARTApp.h"

class SkaaUARTAdaptor final : 
  public sdbus::AdaptorInterfaces< 
    com::ee::malc::skaauart_adaptor, 
    sdbus::ManagedObject_adaptor, 
    sdbus::Properties_adaptor
  >
{
public:
  using CommandStructTy = sdbus::Struct<uint8_t, uint8_t, std::vector<uint8_t>>;

  SkaaUARTAdaptor(sdbus::IConnection& connection, sdbus::ObjectPath path, SkaaUARTApp& app) : 
    AdaptorInterfaces(connection, std::move(path)),
    skaa_uart_app(app)
  {
    registerAdaptor();
  }

  ~SkaaUARTAdaptor()
  {
    unregisterAdaptor();
  }
  
  void Notify(const NotifyType& api) override final
  {
    MalcAPI malc_api(api);
    malcLog(MALC_LOG_DEBUG, std::string("Notify SKAA UART") 
            + std::string(" \n\taccess-type\t: ") + std::to_string(static_cast<uint8_t>(malc_api.access_type)) 
            + std::string(" \n\tsrc\t\t: ") + std::to_string(std::get<0>(malc_api.origin)) + ", " + std::get<1>(malc_api.origin)
            + std::string(" \n\tdest\t\t: ") + std::to_string(std::get<0>(malc_api.destination)) + ", " + std::get<1>(malc_api.destination)
            + std::string(" \n\tcategory\t: ") + std::to_string(malc_api.category)
            + std::string(" \n\tindex\t\t: ") + std::to_string(malc_api.index)
            + std::string(" \n\tpayload-size\t: ") + std::to_string(malc_api.payload.size()));

    Process(api);
  }

  void Process(const MalcAPI& api)
  {
    const uint8_t origin = std::get<0>(api.origin);
    if (origin == API::Origin::SAGE) {
      return;
    }

    switch (api.access_type) {
      case API::AccessType::GET: {
        HandleGet(api);
      } break;
      case API::AccessType::SET: {
        HandleSet(api);
      } break;
      case API::AccessType::EVENT: {
        HandleEvent(api);
      } break;
    }

  }

  void SendCommand(const CommandStructTy& incoming_data)
  {
    SkaaUARTTransaction api {
      .cmd = static_cast<UARTCommand>(std::get<0>(incoming_data)),
      .len = std::get<1>(incoming_data),
    };

    for (uint8_t i = 0; i < api.len; i++) {
      api.payload[i] = std::get<2>(incoming_data)[i];
    }

    uint8_t command_byte = std::get<0>(incoming_data);
    uint8_t length_byte = std::get<1>(incoming_data);
    std::vector<uint8_t> payload = std::get<2>(incoming_data);

    std::cout << "RX from IO Handler:\n";
    std::cout << "  CMD=" << std::to_string(command_byte) << '\n';
    std::cout << "  LEN=" << std::to_string(length_byte) << '\n';

    std::cout << "  PAYLOAD=";
    for (auto elem : payload) {
      std::cout << std::to_string(elem) << ' ';
    }
    std::cout << '\n';
    skaa_uart_app.uart.WriteRaw(api);
  }

private:

  void HandleGet(const MalcAPI& api)
  {
    switch (api.category) {
      case API::Category::POWER: {
        GetPowerAPI(api);
      } break;
      case API::Category::SKAA: {
        GetSkaaAPI(api);
      } break;
    }
  }

  void HandleSet(const MalcAPI& api)
  {
    switch (api.category) {
      case API::Category::POWER: {
        SetPowerAPI(api);
      } break;
      case API::Category::SKAA: {
        SetSkaaAPI(api);
      } break;
    }
  }

  void HandleEvent(const MalcAPI& api)
  {
    switch (api.category) {
      case API::Category::AUDIO: {
        HandleAudioEvent(api);
      } break;
    }
  }

  void GetPowerAPI(const MalcAPI& api)
  {
    switch (api.index) {
      case Power::APIIndex::VOLTAGE_STATUS: {
        uint8_t voltage_index = api.payload[0];
        skaa_uart_app.NotifyVoltageStatus(voltage_index);
      } break;
      case Power::APIIndex::POWER_ENABLE: {
      } break;
    }
  }

  void GetSkaaAPI(const MalcAPI& api)
  {
    switch (api.index) {
      case Skaa::APIIndex::SAGE_MODE: {
        skaa_uart_app.NotifySageMode();
      } break;
      case Skaa::APIIndex::SKAA_API: {
        RegIndex reg = static_cast<RegIndex>(api.payload[0]);
        uint8_t destination = api.payload[1];
        skaa_uart_app.uart.RequestSkaaApi(reg, destination);
      } break;
    }
  }

  void SetPowerAPI(const MalcAPI& api)
  {
    switch (api.index) {
      case Power::APIIndex::VOLTAGE_STATUS: {
        // these aren't settable
      } break;
      case Power::APIIndex::POWER_ENABLE: {
        uint8_t power_index = api.payload[0];
        bool enabled = api.payload[1];
        skaa_uart_app.SetPowerEnable(power_index, enabled);
      } break;
    }
  }

  void SetSkaaAPI(const MalcAPI& api)
  {
    switch (api.index) {
      case Skaa::APIIndex::SAGE_MODE: {
        skaa_uart_app.SetSageMode(static_cast<SageMode>(api.payload[0]));
      } break;
      case Skaa::APIIndex::SKAA_API: {
        RegIndex reg = static_cast<RegIndex>(api.payload[0]);
        uint8_t destination = api.payload[1];
        skaa_uart_app.uart.WriteSkaaApi(reg, destination, &api.payload[2], 8);
      } break;
    }
  }

  void HandleAudioEvent(const MalcAPI& api)
  {
    switch (api.index) {
      case Audio::APIIndex::PLAY: {
        SendSkaaHostCommand(Skaa::HostCommand::PlayPause);
      } break;
      case Audio::APIIndex::PAUSE: {
        SendSkaaHostCommand(Skaa::HostCommand::PlayPause);
      } break;
      case Audio::APIIndex::NEXT: {
        SendSkaaHostCommand(Skaa::HostCommand::NextTrack);
      } break;
      case Audio::APIIndex::PREV: {
        SendSkaaHostCommand(Skaa::HostCommand::PreviousTrack);
      } break;
    }
  }

  void SendSkaaHostCommand(const uint8_t host_cmd)
  {
    RegIndex reg = RegIndex::hCMD;
    uint8_t destination = 0xE0;
    skaa_uart_app.uart.WriteSkaaApi(reg, destination, &host_cmd, 1);
  }


private:
  SkaaUARTApp& skaa_uart_app;
};

#endif // SKAA_UART_ADAPTOR_