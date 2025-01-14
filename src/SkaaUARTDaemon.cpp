

#include <cstdint>
// #include <dbus/dbus.h>
#include <stdio.h>
#include <unistd.h>

#include <sdbus-c++/sdbus-c++.h>
#include "SkaaUART.h"
#include "IoHandleClient.h"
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
  SkaaUART skaa_uart;

  init_daemon();

  // auto connection = sdbus::createSessionBusConnection();

  // sdbus::ServiceName service_name{com::ee::malc::skaauart::INTERFACE};
  // sdbus::ObjectPath server_obj_path{"/com/ee/malc/skaauart/"}; // might need to remove last slash
  // connection->requestName(service_name);
  
  // auto skaa_uart_sdbus_server = std::make_unique<SkaaUARTAdaptor>(
  //   *connection, 
  //   server_obj_path,
  //   skaa_uart
  // );

  // sdbus::ServiceName dest_service{com::ee::malc::iohandle::INTERFACE};
  // sdbus::ObjectPath dest_obj_path{"/com/ee/malc/iohandle/"};
  // auto io_handle_proxy = std::make_unique<IOHandleProxy>(
  //   *connection, 
  //   std::move(dest_service), 
  //   std::move(dest_obj_path)
  // );

  // connection->enterEventLoopAsync();

  // while(true) {

  //   uint8_t num = skaa_uart.CollectSkaaUARTApis(&uart_api_buf[0], uart_api_buf.size());

  //   for (uint8_t api_idx = 0; api_idx < num; api_idx++) {
  //     io_handle_proxy.OnSkaaUART(uart_api_buf[api_idx]);
  //   }

  //   if (should_exit()) {
  //     break;
  //   }

  //   sleep(1);
  // }

  // skaa_uart_sdbus_server.reset();

  // connection->releaseName(service_name);
  // connection->leaveEventLoop();

  return 0;
}