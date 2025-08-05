
#ifndef _SKAA_UART_
#define _SKAA_UART_

#include <array>
#include <iostream>

#include "CircularBuffer.h"
#include "API_Consts.h"
#include "MalcUARTDevice.h"
#include "MalcLog.h"

#include "SkaaUARTCommon.h"

class SkaaUART {
public:
  SkaaUART(std::string dev_string) :
    dev(dev_string, B115200, false)
  {}

  ~SkaaUART() {}

  int Collect(SkaaUARTTransaction* data, uint16_t max_len)
  {
    int n = dev.Read(&rx_buffer[0], kRXSize);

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
        return 0;
      }
    }

    return idx;
  }

  void SendMalcCommand(MalcCommand cmd, uint8_t data0, uint8_t data1)
  {
    std::array<uint8_t, 5> buf = {{
      static_cast<uint8_t>(UARTCommand::MALC_CMD_TO_X2),
      3,
      static_cast<uint8_t>(cmd),
      data0,
      data1
    }};

    malcLog(MALC_LOG_DEBUG, "Sending Malc Command over UART -> cmd: " + std::to_string(static_cast<uint8_t>(cmd)) + " data0: " + std::to_string(data0) + " data1: " + std::to_string(data1));
    dev.Write(&buf[0], buf.size());
  }
  
  void WriteSkaaApi(RegIndex reg, uint8_t destination, const uint8_t* data, uint8_t len)
  {
    static const uint8_t kMaxDataLen = 8;
    uint8_t true_len = std::min(len, kMaxDataLen);

    std::array<uint8_t, 12> buf = {{
      static_cast<uint8_t>(UARTCommand::WRITE),
      true_len + 2,
      static_cast<uint8_t>(reg),
      destination
    }};

    for (uint8_t i = 0; i < true_len; i++) {
      buf[i + 4] = data[i];
    }

    malcLog(MALC_LOG_DEBUG, "Writing SKAA API over UART -> reg: " + std::to_string(static_cast<uint8_t>(reg)) + " destination: " + std::to_string(destination) + " len: " + std::to_string(true_len));
    dev.Write(&buf[0], true_len + 4);
  }
  
  void WriteRaw(SkaaUARTTransaction& api)
  {
    static const uint8_t kMaxDataLen = 8;
    uint8_t true_len = std::min(api.len, kMaxDataLen);

    std::array<uint8_t, 12> buf = {{
      static_cast<uint8_t>(api.cmd),
      true_len,
    }};

    for (uint8_t i = 0; i < true_len; i++) {
      buf[i + 2] = api.payload[i];
    }

    malcLog(MALC_LOG_DEBUG, "Writing Raw over UART -> cmd: " + std::to_string(static_cast<uint8_t>(api.cmd)) + " len: " + std::to_string(true_len));
    dev.Write(&buf[0], true_len + 2);
  }
  
  void RequestSkaaApi(RegIndex reg, uint8_t destination)
  {
    std::array<uint8_t, 4> buf = {{
      static_cast<uint8_t>(UARTCommand::READ),
      2,
      static_cast<uint8_t>(reg),
      destination
    }};

    malcLog(MALC_LOG_DEBUG, "Requesting SKAA API over UART -> reg: " + std::to_string(static_cast<uint8_t>(reg)) + " destination: " + std::to_string(destination));
    dev.Write(&buf[0], buf.size());
  }

private:
  void Reset(void)
  {
    proc_buffer.FlushFromReader();
    rx_state = UARTState::IDLE;
  }

  bool ProcessRX(SkaaUARTTransaction* data, uint16_t data_idx)
  {
    // UART interface state machine. If a complete request has not yet been
    // received, we can bail and resume where we left off in the next slice.
    if (rx_state == UARTState::IDLE) {
      if (!OnIdleRTL()) {
        return false;
      }
    }

    if (IsPayloadReady()) {

      timeout_counter = 0;

      switch (rx_state) {
        case UARTState::REQ_RESPONSE: {
          return OnRequestResponse(data, data_idx);
        }
        case UARTState::MALC_CMD: {
          return OnMalcCmd(data, data_idx);
        }
        case UARTState::ACK: {
          return OnACK(data, data_idx);
        }
        case UARTState::NACK: {
          return OnNACK(data, data_idx);
        }
        default: {
          Reset();
          return false;
        }
      }
    }
    return false;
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

  bool OnACK(SkaaUARTTransaction*, uint16_t)
  {
    uint8_t len = proc_buffer.Pop();
    
    for (uint16_t i = 0; i < len; i++) {
      proc_buffer.Pop();
    }
    
    rx_state = UARTState::IDLE;

    return false;
  }

  bool OnNACK(SkaaUARTTransaction*, uint16_t)
  {
    uint8_t len = proc_buffer.Pop();
    
    for (uint16_t i = 0; i < len; i++) {
      proc_buffer.Pop();
    }
    
    rx_state = UARTState::IDLE;

    return false;
  }

  bool OnMalcCmd(SkaaUARTTransaction* data, uint16_t data_idx)
  {
    data[data_idx].cmd = UARTCommand::MALC_CMD_TO_MPU;

    data[data_idx].len = proc_buffer.Pop();
    
    for (uint16_t i = 0; i < data[data_idx].len; i++) {
      data[data_idx].payload[i] = proc_buffer.Pop();
    }
    
    rx_state = UARTState::IDLE;

    return true;
  }

  bool OnRequestResponse(SkaaUARTTransaction* data, uint16_t data_idx)
  {
    data[data_idx].cmd = UARTCommand::REQ_RESPONSE;

    data[data_idx].len = proc_buffer.Pop();
    
    for (uint16_t i = 0; i < data[data_idx].len; i++) {
      data[data_idx].payload[i] = proc_buffer.Pop();
    }
    
    rx_state = UARTState::IDLE;

    return true;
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
  MalcUARTDevice dev;
  static const uint16_t kRXSize = 512;

  CircularBuffer<uint8_t, kMaxPayloadLen * 2> proc_buffer;
  std::array<uint8_t, kRXSize> rx_buffer;

  UARTState rx_state = UARTState::IDLE;

  uint8_t timeout_counter = 0;

};


#endif // _SKAA_UART_