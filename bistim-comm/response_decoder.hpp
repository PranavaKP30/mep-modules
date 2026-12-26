#pragma once
#include <stdint.h>
#include <stdio.h>

static inline void decodeInstrumentStatus(uint8_t status)
{
    printf("Instrument Status (0x%02X):\n", status);
    printf("Standby: %s\n", (status & (1 << 0)) ? "YES" : "no");
    printf("Armed: %s\n", (status & (1 << 1)) ? "YES" : "no");
    printf("Ready: %s\n", (status & (1 << 2)) ? "YES" : "no");
    printf("Coil present: %s\n", (status & (1 << 3)) ? "YES" : "no");
    printf("Replace coil: %s\n", (status & (1 << 4)) ? "YES" : "no");
    printf("Error present: %s\n", (status & (1 << 5)) ? "YES" : "no");
    if (status & (1 << 5))
        printf("Error type: %s\n", (status & (1 << 6)) ? "FATAL" : "non-fatal");
    printf("Remote control: %s\n", (status & (1 << 7)) ? "active" : "inactive");
}

static inline void decodeParameterSettings(const uint8_t* buf, int n)
{
    if (n < 12) {
        printf("Short parameter settings response (%d bytes)\n", n);
        return;
    }

    decodeInstrumentStatus(buf[1]);

    int power_a = (buf[2] - 0x30) * 100 + (buf[3] - 0x30) * 10 + (buf[4] - 0x30);
    int power_b = (buf[5] - 0x30) * 100 + (buf[6] - 0x30) * 10 + (buf[7] - 0x30);
    int interval = (buf[8] - 0x30) * 100 + (buf[9] - 0x30) * 10 + (buf[10] - 0x30);

    printf("Power A: %d%%\n", power_a);
    printf("Power B: %d%%\n", power_b);
    printf("Pulse Interval: %d ms\n", interval);
}

static inline void decodeResponse(uint8_t cmd_byte, const uint8_t* buf, int n)
{
    if (n <= 0) {
        printf("no response\n");
        return;
    }

    if (n == 1 && buf[0] == '?') {
        printf("Invalid command: 0x%02X\n", cmd_byte);
        return;
    }

    if (n < 3) {
        printf("Short response (%d byte%s):", n, n == 1 ? "" : "s");
        for (int i = 0; i < n; i++) printf(" %02X", buf[i]);
        printf("\n");
        return;
    }

    // Verify acknowledgement byte
    if (buf[0] != cmd_byte) {
        printf("Wrong ack byte: recieved 0x%02X, expected 0x%02X\n", buf[0], cmd_byte);
    } else {
        printf("Ack command byte: 0x%02X\n", buf[0]);
    }

    // Check for error responses in second byte
    if (buf[1] == '?') {
        printf("Faulty data provided\n");
        return;
    }
    if (buf[1] == 'S') {
        printf("Valid data provided but command conflicts with current system configuration\n");
        return;
    }

    // Decode instrument status byte and or Get Parameter Settings
    if (cmd_byte == 0x4A) {
        decodeParameterSettings(buf, n);
    } else {
        decodeInstrumentStatus(buf[1]);
    }
}
