
#include <SkaaUART.h>
#include <array>

int main(int argc, char* argv[])
{
  
  SkaaUART skaa_uart;

  skaa_uart.send_malc_command(
    MalcCommand::SPH, 
    0
  );

  return 0;
}

