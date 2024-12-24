
#ifndef _SKAA_UART_DEVICE_
#define _SKAA_UART_DEVICE_

#include <cstdint>
#include <errno.h>
#include <fcntl.h> 
#include <string>
#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <cstring>

#include "CircularBuffer.h"

#include "SkaaUARTCommon.h"

class SkaaUARTDevice {
public:

  SkaaUARTDevice(std::string dev_adapter)
  {
    OpenUART(dev_adapter);
  }

  ~SkaaUARTDevice(void)
  {
    CloseUART();
  }

  int Read(uint8_t* data, uint16_t len)
  {
    return read(fd, &data[0], len);
  }

  int Write(uint8_t* data, uint16_t len)
  {
    return write(fd, &data[0], len);
  }

private:
  int OpenUART(std::string dev_adapter)
  {
    fd = open((dev_adapter).c_str(), O_RDWR);
    if (fd < 0) {
      return -EBADF;
    }

    if (SetInterfaceAttribs(fd, B115200, 0) < 0) {
      return -EIO;
    }

    if (SetBlocking(fd, 0) < 0) {
      return -EIO;
    }

    is_device_open = true;

    return 0;
  }

  void CloseUART(void)
  {
    close(fd);
    is_device_open = true;
  }


  int SetInterfaceAttribs(int fd, int speed, int parity)
  {
    struct termios tty;
    if (tcgetattr(fd, &tty) != 0) {
      return -1;
    }

    cfsetospeed(&tty, speed);
    cfsetispeed(&tty, speed);

    tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;     // 8-bit chars
    // disable IGNBRK for mismatched speed tests; otherwise receive break
    // as \000 chars
    tty.c_iflag &= ~IGNBRK;         // disable break processing
    tty.c_lflag = 0;                // no signaling chars, no echo,
                                    // no canonical processing
    tty.c_oflag = 0;                // no remapping, no delays
    tty.c_cc[VMIN]  = 0;            // read doesn't block
    tty.c_cc[VTIME] = 5;            // 0.5 seconds read timeout

    tty.c_iflag &= ~(IXON | IXOFF | IXANY); // shut off xon/xoff ctrl

    tty.c_cflag |= (CLOCAL | CREAD);// ignore modem controls,
                                    // enable reading
    tty.c_cflag &= ~(PARENB | PARODD);      // shut off parity
    tty.c_cflag |= parity;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CRTSCTS;

    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
      return -1;
    }

    return 0;
  }

  int SetBlocking(int fd, int should_block)
  {
    struct termios tty;
    memset(&tty, 0, sizeof(tty));
    if (tcgetattr(fd, &tty) != 0) {
      return -1;
    }

    tty.c_cc[VMIN]  = should_block ? 1 : 0;
    tty.c_cc[VTIME] = 5;            // 0.5 seconds read timeout

    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
      return -1;
    }
    return 0;
  }

private:
  int fd;
  bool is_device_open = false;
};


#endif // _SKAA_UART_DEVICE_