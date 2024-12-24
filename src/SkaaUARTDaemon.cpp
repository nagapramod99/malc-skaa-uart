

#include "SkaaUART.h"

#include <unistd.h>
#include <stdio.h>
#include <cstdint>

// static const uint8_t kNumReads = 10;
// static const std::array<SkaaUartApi, 32> uart_api_buf;

int main(int argc, char* argv[])
{
  SkaaUART skaa_uart;

  // change to the "/" directory
  int nochdir = 0;

  // redirect standard input, output and error to /dev/null
  // this is equivalent to "closing the file descriptors"
  int noclose = 0;

  // glibc call to daemonize this process without a double fork
  if(daemon(nochdir, noclose))
    perror("daemon");

  // our process is now a daemon!
  for(uint16_t i = 0; i < 10; i++) {
    
    // uint8_t num = skaa_uart.CollectSkaaUARTApis(&uart_api_buf, uart_api_buf.size());

    sleep(1);
  }

  return 0;
}