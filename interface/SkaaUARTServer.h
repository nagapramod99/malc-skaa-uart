#include "examplemanager-planet1-server-glue.h"
#include <sdbus-c++/sdbus-c++.h>
#include <iostream>
#include <memory>

using sdbus::ObjectPath;

class SkaaUARTAdaptor final : 
  public sdbus::AdaptorInterfaces< 
    org::sdbuscpp::ExampleManager::Planet1_adaptor, 
    sdbus::ManagedObject_adaptor, 
    sdbus::Properties_adaptor
  >
{
public:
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

  void SendCommand(CustomStructTy my_struct)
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

// int main()
// {
//     auto connection = sdbus::createSessionBusConnection();
//     sdbus::ServiceName serviceName{"org.sdbuscpp.examplemanager"};
//     connection->requestName(serviceName);
//     connection->enterEventLoopAsync();

//     auto manager = std::make_unique<ManagerAdaptor>(*connection, ObjectPath{"/org/sdbuscpp/examplemanager"});
//     while (true)
//     {
//         printCountDown("Creating PlanetAdaptor in ", 5);
//         auto earth = std::make_unique<PlanetAdaptor>(*connection, ObjectPath{"/org/sdbuscpp/examplemanager/Planet1/Earth"}, "Earth", 7'874'965'825);
//         printCountDown("Creating PlanetAdaptor in ", 5);
//         auto trantor = std::make_unique<PlanetAdaptor>(*connection, ObjectPath{"/org/sdbuscpp/examplemanager/Planet1/Trantor"}, "Trantor", 40'000'000'000);
//         printCountDown("Creating PlanetAdaptor in ", 5);
//         auto laconia = std::make_unique<PlanetAdaptor>(*connection, ObjectPath{"/org/sdbuscpp/examplemanager/Planet1/Laconia"}, "Laconia", 231'721);
//         printCountDown("Removing PlanetAdaptor in ", 5);
//         earth.reset();
//         printCountDown("Removing PlanetAdaptor in ", 5);
//         trantor.reset();
//         printCountDown("Removing PlanetAdaptor in ", 5);
//         laconia.reset();
//     }

//     connection->releaseName(serviceName);
//     connection->leaveEventLoop();
//     return 0;
// }