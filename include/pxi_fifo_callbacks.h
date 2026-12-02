#ifndef FFTA2_PXI_FIFO_CALLBACKS_H
#define FFTA2_PXI_FIFO_CALLBACKS_H

#include "types.h"

typedef void (*PxiFifoReceiveCallback)(u32 tag, u32 data, u32 error);
enum { PXI_FIFO_TAG_COUNT = 32 };

extern PxiFifoReceiveCallback FifoRecvCallbackTable[PXI_FIFO_TAG_COUNT];

typedef char PxiFifoCallbackTableSizeCheck[(sizeof(FifoRecvCallbackTable) == 0x80) ? 1 : -1];

#endif
