
#ifndef _SKAA_UART_
#define _SKAA_UART_

#include <errno.h>
#include <fcntl.h> 
#include <string.h>
#include <termios.h>
#include <unistd.h>

#include "CircularBuffer.h"

#include "SkaaUARTCommon.h"

class SkaaUART {
public:
  int CollectSkaaUARTApis(SkaaUartApi* data, uint16_t max_len)
  {
    int n = read(fd, &rx_buffer[0], kRXSize);

    uint16_t idx = 0;
    for (uint16_t i = 0; i < n; i++) {

      // push one byte into processing buffer
      proc_buffer.Push(rx_buffer[i]);

      if (ProcessRX(data, idx)) {
        idx++;
      }
    }

    // If timeout, reset state
    if (timeout_counter) {
      timeout_counter--;
      if (!timeout_counter) {
        Reset();
        return false;
      }
    }

  }

private:

  void Reset(void)
  {
    rxBuffer_.FlushFromReader();
    rx_state = UARTState::IDLE;
  }

  bool ProcessRX(SkaaUartApi* data, uint16_t data_idx)
  {
    // UART interface state machine. If a complete request has not yet been
    // received, we can bail and resume where we left off in the next slice.
    if (rx_state == UARTState::IDLE) {
      if (!OnIdleRTL()) {
        return false;
      }
    }

    if (IsPayloadReady()) {
      uint16_t length = rxBuffer_.Pop();

      timeout_counter = 0;

      switch (rx_state) {
        case UARTState::REQ_RESPONSE: {
          return OnRequestResponse(length);
        }
        case UARTState::MALC_CMD: {
          return OnMalcCmd(length);
        }
        case UARTState::ACK: {
          return OnACK(length);
        }
        case UARTState::NACK: {
          return OnNACK(length);
        }
        default: {
          Reset();
          return false;
        }
      }
    }
  }

  bool OnIdleRTL()
  {
    if (!proc_buffer.HasData()) {
      return false;
    }

    UARTCommand cmd = static_cast<UARTCommand>(proc_buffer.Pop());
    
    if (cmd == UARTCommand::REQ_RESPONSE) {
      rx_state = UARTState::REQ_RESPONSE;
    } else if (cmd == UARTCommand::MALC_CMD_TO_MPU) {
      rx_state = UARTState::MALC_CMD;
    } else if (cmd == UARTCommand::ACK) {
      rx_state = UARTState::ACK;
    } else if (cmd == UARTCommand::NACK) {
      rx_state = UARTState::NACK;
    } else {
      Reset();
      return false;
    }

    timeout_counter = 50;

    return true;
  }

  void OnMALCCmd(uint16_t length)
  {
    
    MalcCommand cmd = static_cast<MalcCommand>(proc_buffer.Pop());
    uint16_t datum = proc_buffer.Pop();
    
    for (uint16_t i = 0; i < length - 2; i++) {
      proc_buffer.Pop();
    }
    
    switch (cmd) {
      case MalcCommand::SPH: {
        board::soft_power.Set(datum);
        break;
      }
      case MalcCommand::REM_EN: {
        board::rem_en.Set(datum);
        break;
      }
      case MalcCommand::AMP_EN: {
        board::amp_stby.Set(datum);
        break;
      }
      default: {
        break;
      }
    }

    state_ = UARTState::IDLE;
  }

  bool IsPayloadReady(void)
  {
    if (!proc_buffer.HasData()) {
      return false;
    }

    uint16_t length = proc_buffer.Front();

    return proc_buffer.size() > length;
  }

private:
  SkaaUARTDevice dev;
  static const uint16_t kRXSize = 512;

  CircularBuffer<uint8_t, kMaxPayloadLen * 2> proc_buffer;
  std::array<uint8_t, kRXSize> rx_buffer;

  UARTState rx_state = UARTState::IDLE;

};


#endif // _SKAA_UART_