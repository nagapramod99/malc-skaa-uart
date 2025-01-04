#ifndef SKAA_UART_ADAPTOR_
#define SKAA_UART_ADAPTOR_

#include <iostream>
#include <memory>
#include <sdbus-c++/sdbus-c++.h>

#include "skaa-uart-glue-adaptor.h"

using sdbus::ObjectPath;

class SkaaUARTAdaptor final : 
  public sdbus::AdaptorInterfaces< 
    com::ee::malc::skaauart_proxy, 
    sdbus::ManagedObject_adaptor, 
    sdbus::Properties_adaptor
  >
{
public:
  using CommandStructTy = const sdbus::Struct<uint8_t, uint8_t, std::vector<uint8_t>>

  SkaaUARTAdaptor(sdbus::IConnection& connection, sdbus::ObjectPath path, SkaaUART& skaa_uart_) : 
    AdaptorInterfaces(connection, std::move(path)),
    skaa_uart(skaa_uart_)
  {
    registerAdaptor();
    emitInterfacesAddedSignal({sdbus::InterfaceName{com::ee::malc::skaauart::INTERFACE_NAME}});
  }

  ~SkaaUARTAdaptor()
  {
    emitInterfacesRemovedSignal({sdbus::InterfaceName{com::ee::malc::skaauart::INTERFACE_NAME}});
    unregisterAdaptor();
  }

  void SendCommand(CommandStructTy& my_struct)
  {
    SkaaUartApi api {
      .cmd = static_cast<UARTCommand>(my_struct[0]),
      .len = my_struct[1],
    }

    for (uint8_t i = 0; i < len; i++) {
      api.data[i] = my_struct[2][i];
    }

    skaa_uart.WriteRaw(api);
  }


private:
  SkaaUART& skaa_uart;
};

#endif // SKAA_UART_ADAPTOR_