#ifndef FFTA2_GRAPHICS_TRANSFER_OPERATION_H
#define FFTA2_GRAPHICS_TRANSFER_OPERATION_H

#include "types.h"

typedef void (*GraphicsTransferOperation)(u32 source, u32 destination, u32 byteCount);

extern const GraphicsTransferOperation gGraphicsTransferOperations[37];

#endif
