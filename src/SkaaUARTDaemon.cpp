

#include <cstdint>
// #include <dbus/dbus.h>
#include <stdio.h>
#include <unistd.h>

#include <sdbus-c++/sdbus-c++.h>
#include "SkaaUART.h"
#include "IoHandlerProxy.h"
#include "SkaaUARTAdaptor.h"

static const uint8_t kNumReads = 10;
static std::array<SkaaUartApi, 32> uart_api_buf = {{}};

void init_daemon(void)
{
  // change to the "/" directory
  int nochdir = 0;

  // redirect standard input, output and error to /dev/null
  // this is equivalent to "closing the file descriptors"
  int noclose = 0;

  // glibc call to daemonize this process without a double fork
  if(daemon(nochdir, noclose))
    perror("daemon");

  // our process is now a daemon!
}

bool should_exit(void)
{
  return false;
}

int main(int argc, char* argv[])
{
  SkaaUART skaa_uart("/dev/ttyS3");

  // init_daemon();

  auto connection = sdbus::createSystemBusConnection();

  sdbus::ServiceName service_name{com::ee::malc::skaauart_adaptor::INTERFACE_NAME};
  sdbus::ObjectPath server_obj_path{"/com/ee/malc/skaauart"}; // might need to remove last slash
  connection->requestName(service_name);
  
  
  auto skaa_uart_sdbus_server = std::make_unique<SkaaUARTAdaptor>(
    *connection, 
    server_obj_path,
    skaa_uart
  );

  sdbus::ServiceName dest_service{com::ee::malc::iohandler_proxy::INTERFACE_NAME};
  sdbus::ObjectPath dest_obj_path{"/com/ee/malc/iohandle"};
  auto io_handler_proxy = IoHandlerProxy(
    *connection, 
    std::move(dest_service), 
    std::move(dest_obj_path)
  );

  connection->enterEventLoopAsync();

    std::cout << "entering loop\n";
  while(true) {

    std::cout << "loop...\n";

    uint8_t num = skaa_uart.CollectSkaaUARTApis(&uart_api_buf[0], uart_api_buf.size());

    for (uint8_t api_idx = 0; api_idx < num; api_idx++) {
      auto& elem = uart_api_buf[api_idx];
      auto& payload = elem.payload;
      IoHandlerProxy::CommandStructTy data = {
        static_cast<uint8_t>(elem.cmd),
        static_cast<uint8_t>(elem.len),
        std::vector<uint8_t>(payload.begin(), payload.end())
      };
      io_handler_proxy.OnSkaaUART(data);
    }

    if (should_exit()) {
      break;
    }

    sleep(1);
  }

  skaa_uart_sdbus_server.reset();

  connection->releaseName(service_name);
  connection->leaveEventLoop();

  return 0;
}