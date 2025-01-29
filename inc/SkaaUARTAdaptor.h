#ifndef SKAA_UART_ADAPTOR_
#define SKAA_UART_ADAPTOR_

#include <iostream>
#include <memory>
#include <sdbus-c++/sdbus-c++.h>

#include "skaa-uart-adaptor.h"

using sdbus::ObjectPath;

class SkaaUARTAdaptor final : 
  public sdbus::AdaptorInterfaces< 
    com::ee::malc::skaauart_adaptor, 
    sdbus::ManagedObject_adaptor, 
    sdbus::Properties_adaptor
  >
{
public:
  using CommandStructTy = sdbus::Struct<uint8_t, uint8_t, std::vector<uint8_t>>;

  SkaaUARTAdaptor(sdbus::IConnection& connection, sdbus::ObjectPath path, SkaaUART& skaa_uart_) : 
    AdaptorInterfaces(connection, std::move(path)),
    skaa_uart(skaa_uart_)
  {
    registerAdaptor();
  }

  ~SkaaUARTAdaptor()
  {
    unregisterAdaptor();
  }

  void SendCommand(const CommandStructTy& my_struct)
  {
    SkaaUartApi api {
      .cmd = static_cast<UARTCommand>(std::get<0>(my_struct)),
      .len = std::get<1>(my_struct),
    };

    for (uint8_t i = 0; i < api.len; i++) {
      api.payload[i] = std::get<2>(my_struct)[i];
    }

    skaa_uart.WriteRaw(api);
  }


private:
  SkaaUART& skaa_uart;
};

#endif // SKAA_UART_ADAPTOR_