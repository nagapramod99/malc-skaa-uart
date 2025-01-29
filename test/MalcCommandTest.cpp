
#include <SkaaUART.h>
#include <array>

int main(int argc, char* argv[])
{
  
  SkaaUART skaa_uart("/dev/ttyS3");

  skaa_uart.SendMalcCommand(
    MalcCommand::SPH, 
    0
  );

  return 0;
}

