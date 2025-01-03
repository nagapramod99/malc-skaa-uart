/**
 * Example of a D-Bus client which implements org.freedesktop.DBus.ObjectManager
 *
 * The example uses the generated stub API layer to listen to interfaces added to new objects under
 * "org.sdbuscpp.examplemanager". If added, we access "org.sdbuscpp.ExampleManager.Planet1" to print
 * info like this:
 * /org/sdbuscpp/examplemanager/Planet1/Earth added:	org.sdbuscpp.ExampleManager.Planet1
 * Earth has a population of 7874965825.
 *
 */

#include "examplemanager-planet1-client-glue.h"
#include <sdbus-c++/sdbus-c++.h>
#include <iostream>
#include <thread>

class IOHandleProxy final : public sdbus::ProxyInterfaces< com::ee::malc::iohandle_proxy >
{
public:
    IOHandleProxy(sdbus::IConnection& connection, sdbus::ServiceName destination, sdbus::ObjectPath path)
    : ProxyInterfaces(connection, std::move(destination), std::move(path))
    {
        registerProxy();
    }

    ~IOHandleProxy()
    {
        unregisterProxy();
    }
};


// int main()
// {
//     auto connection = sdbus::createSessionBusConnection();

//     sdbus::ServiceName destination{"org.sdbuscpp.examplemanager"};
//     sdbus::ObjectPath objectPath{"/org/sdbuscpp/examplemanager"};
//     auto managerProxy = std::make_unique<ManagerProxy>(*connection, std::move(destination), std::move(objectPath));
//     try {
//         managerProxy->handleExistingObjects();
//     }
//     catch (const sdbus::Error& e) {
//         if (e.getName() == "org.freedesktop.DBus.Error.ServiceUnknown") {
//             std::cout << "Waiting for server to start ..." << std::endl;
//         }
//     }

//     connection->enterEventLoop();
//     return 0;
// }