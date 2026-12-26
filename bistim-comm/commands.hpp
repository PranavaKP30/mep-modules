#pragma once
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <termios.h>
#include "response_decoder.hpp"

#define WRITE_WAIT    60000   // 60ms — let in-flight EXEC echo bytes arrive before flush
#define RESPONSE_WAIT 300000  // 300ms — wait for device response after sending
#define BUF_VAL       100

static inline void enableRemoteControl(int fd)
{
    tcflush(fd, TCIFLUSH);
    uint8_t cmd[3] = {0x51, 0x40, 0x6E};
    write(fd, cmd, 3);
    tcflush(fd, TCIFLUSH);
}

static inline void disableRemoteControl(int fd)
{
    tcflush(fd, TCIFLUSH);
    uint8_t cmd[3] = {0x52, 0x40, 0x6D};
    write(fd, cmd, 3);
    tcflush(fd, TCIFLUSH);
}

// Helper Function: write, wait, optionally read response
static inline void _sendCmd(int fd, uint8_t* data, int size, bool read_response = true, bool read_command = true)
{
    if (read_command){
        printf("Command:");
        for (int i = 0; i < size; i++) printf(" %02X", data[i]);
        printf("\n");
    }

    usleep(WRITE_WAIT);
    tcflush(fd, TCIFLUSH);
    write(fd, data, size);
    usleep(RESPONSE_WAIT);

    if (read_response) {

        uint8_t buf[BUF_VAL];
        int n = read(fd, buf, sizeof(buf));
        printf("Received (%d byte%s):", n, n == 1 ? "" : "s");
        for (int i = 0; i < n; i++) printf(" %02X", buf[i]);
        printf("\n");
        decodeResponse(data[0], buf, n);
    } else {
        tcflush(fd, TCIFLUSH);  // discard response bytes
    }
}

// Fixed 3-byte commands

static inline void armStimulator(int fd)
{
    uint8_t cmd[3] = {0x45, 0x42, 0x78};  // EBx
    _sendCmd(fd, cmd, 3, false, true);
    usleep(200000);  // wait for arm transition
    uint8_t poll[3] = {0x51, 0x40, 0x6E};
    _sendCmd(fd, poll, 3, true, false);
}

static inline void disarmStimulator(int fd)
{
    uint8_t cmd[3] = {0x45, 0x41, 0x79};  // EAy
    _sendCmd(fd, cmd, 3, false, true);
    usleep(100000);  // wait for disarm transition
    uint8_t poll[3] = {0x51, 0x40, 0x6E};
    _sendCmd(fd, poll, 3, true, false);
}

static inline void triggerPulse(int fd)
{
    uint8_t cmd[3] = {0x45, 0x48, 0x72};  // EHr
    _sendCmd(fd, cmd, 3, false, true);
    usleep(100000);  // wait for trigger to complete
    uint8_t poll[3] = {0x51, 0x40, 0x6E};
    _sendCmd(fd, poll, 3, true, false);
}

static inline void getParameterSettings(int fd)
{
    uint8_t cmd[3] = {0x4A, 0x40, 0x75};
    _sendCmd(fd, cmd, 3);
}

// Variable 5-byte commands

static inline void _sendEncodedValue(int fd, uint8_t cmd_byte, int value, bool read_response = true, bool read_command = true)
{
    uint8_t hundreds = 48 + (value / 100);
    uint8_t tens     = 48 + ((value % 100) / 10);
    uint8_t units    = 48 + (value % 10);
    uint8_t checksum = ~(uint8_t)(cmd_byte + hundreds + tens + units);
    uint8_t packet[5] = {cmd_byte, hundreds, tens, units, checksum};
    _sendCmd(fd, packet, 5, read_response, read_command);
}

static inline void setPowerLevelA(int fd, int level, bool read_response = true, bool read_command = true)
{
    if (level < 0) level = 0;
    if (level > 100) level = 100;
    _sendEncodedValue(fd, 0x40, level, read_response, read_command);
}

static inline void setPowerLevelB(int fd, int level, bool read_response = true, bool read_command = true)
{
    if (level < 0) level = 0;
    if (level > 100) level = 100;
    _sendEncodedValue(fd, 0x41, level, read_response, read_command);
}

static inline void setPulseInterval(int fd, int ms, bool read_response = true, bool read_command = true)
{
    if (ms < 0) ms = 0;
    if (ms > 999) ms = 999;
    _sendEncodedValue(fd, 0x43, ms, read_response, read_command);
}

// Other Commands
static inline void runCommand(int fd, uint8_t cmd_size, uint8_t data[4])
{
    uint8_t sum = 0;
    for (int i = 0; i < cmd_size - 1; i++)
        sum += data[i];

    uint8_t packet[cmd_size];
    for (int i = 0; i < cmd_size - 1; i++)
        packet[i] = data[i];
    packet[cmd_size - 1] = ~sum;

    _sendCmd(fd, packet, cmd_size);
}
