#ifndef WIRELESS_WM_FIFO_BUFFERS_H
#define WIRELESS_WM_FIFO_BUFFERS_H

#include "types.h"

typedef struct {
    u16 commandWord;
    u8 payload[0xfe];
} WirelessWmFifoCommand;

extern WirelessWmFifoCommand fifoBuf[10];

#endif
