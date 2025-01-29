#ifndef IO_HANDLER_PROXY_
#define IO_HANDLER_PROXY_

#include <iostream>
#include <sdbus-c++/sdbus-c++.h>
#include <thread>

#include "io-handler-proxy.h"

class IOHandlerProxy final : public sdbus::ProxyInterfaces< com::ee::malc::iohandler_proxy >
{
public:

  using CommandStructTy = sdbus::Struct<uint8_t, uint8_t, std::vector<uint8_t>>;
  
  IOHandlerProxy(sdbus::IConnection& connection, sdbus::ServiceName destination, sdbus::ObjectPath path)
  : ProxyInterfaces(connection, std::move(destination), std::move(path))
  {
    registerProxy();
  }

  ~IOHandlerProxy()
  {
    unregisterProxy();
  }
};

#endif // IO_HANDLER_PROXY_