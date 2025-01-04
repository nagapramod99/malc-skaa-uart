#ifndef IO_HANDLE_PROXY_
#define IO_HANDLE_PROXY_

#include <iostream>
#include <sdbus-c++/sdbus-c++.h>
#include <thread>

#include "io-handle-glue-proxy.h"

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

#endif // IO_HANDLE_PROXY_