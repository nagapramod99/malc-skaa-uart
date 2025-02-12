
#include <SkaaUART.h>
#include <array>

int main(int argc, char* argv[])
{
  
  SkaaUART skaa_uart("/dev/ttyS3");

  skaa_uart.SendMalcCommand(
    MalcCommand::SET_EN, 
    Power::Enable::PWR_EN,
    1
  );

  return 0;
}

