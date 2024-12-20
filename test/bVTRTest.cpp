
#include <SkaaUART.h>
#include <array>

int main(int argc, char* argv[])
{
  SkaaUART skaa_uart;

  static const uint8_t destination = 0xFF;
  static const std::array<uint8_t, 1> data = {{0xA0}};

  skaa_uart.write_skaa_api(
    RegIndex::bVTR, 
    destination,
    data.data(),
    data.size()
  );

  skaa_uart.request_skaa_api(
    RegIndex::bVTR, 
    destination
  );

  return 0;
}

