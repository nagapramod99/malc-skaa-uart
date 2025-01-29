
#include <SkaaUART.h>
#include <array>

static const uint8_t kNumReads = 10;
static std::array<SkaaUartApi, 32> uart_api_buf = {{}};

int main(int argc, char* argv[])
{
  SkaaUART skaa_uart("/dev/ttyS3");

  for (uint8_t i = 0; i < kNumReads; i++) {

    uint8_t num = skaa_uart.CollectSkaaUARTApis(&uart_api_buf[0], uart_api_buf.size());

    for (uint8_t api_idx = 0; api_idx < num; api_idx++) {
      std::cout << "CMD: " << static_cast<uint8_t>(uart_api_buf[api_idx].cmd) << ' '; 
      std::cout << "len: " << uart_api_buf[api_idx].len << ' '; 
      std::cout << "payload: ";
      for (uint8_t j = 0; j < uart_api_buf[api_idx].len; j++) {
        std::cout << uart_api_buf[api_idx].payload[j] << ' '; 
      }
      std::cout << '\n';
    }
  }

  return 0;
}

