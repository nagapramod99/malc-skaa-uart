
#include <SkaaUART.h>
#include <array>

int main(int argc, char* argv[])
{
  SkaaUART skaa_uart;

  static const uint8_t destination = 0xFF;
  static const std::array<uint8_t, 1> data = {{0xA0}};

  skaa_uart.WriteSkaaApi(
    RegIndex::bVTR, 
    destination,
    data.data(),
    data.size()
  );

  skaa_uart.RequestSkaaApi(
    RegIndex::bVTR, 
    destination
  );

  return 0;
}

