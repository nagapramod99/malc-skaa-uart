#include <cstdint>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>

#include <sdbus-c++/sdbus-c++.h>

#include "SkaaUART.h"
#include "IOHandlerProxy.h"
#include "SkaaUARTAdaptor.h"

#include "MalcLog.h"

static const uint8_t kNumReads = 10;
static bool kill_daemon = false;

void sigint_handler(int dummy)
{
    kill_daemon = true;
}

void init_daemon(void)
{
  signal(SIGINT, sigint_handler);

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
  return kill_daemon;
}

int main(int argc, char* argv[])
{

  initMalcLog("skaa_uart_daemon.log");
  setLogLevel(MALC_LOG_DEBUG);

  init_daemon();

  auto connection = sdbus::createSystemBusConnection();

  sdbus::ServiceName adaptor_service{com::ee::malc::skaauart_adaptor::INTERFACE_NAME};
  sdbus::ObjectPath adaptor_obj_path{"/com/ee/malc/skaauart"};

  sdbus::ServiceName dest_service{com::ee::malc::iohandler_proxy::INTERFACE_NAME};
  sdbus::ObjectPath dest_obj_path{"/com/ee/malc/iohandler"};

  connection->requestName(adaptor_service);
  
  auto io_handler_proxy = IOHandlerProxy(
    *connection,
    std::move(dest_service),
    std::move(dest_obj_path)
  );

  SkaaUARTApp skaa_uart_app(io_handler_proxy);

  auto skaa_uart_sdbus_adaptor = std::make_unique<SkaaUARTAdaptor>(
    *connection, 
    adaptor_obj_path,
    skaa_uart_app
  );

  connection->enterEventLoopAsync();

  while(true) {
    // std::cout << "loop...\n";

    skaa_uart_app.Tick();

    if (should_exit()) {
      break;
    }

    usleep(5);
  }

  skaa_uart_sdbus_adaptor.reset();

  connection->releaseName(adaptor_service);
  connection->leaveEventLoop();

  deinitMalcLog(malc_log.get());

  return 0;
}