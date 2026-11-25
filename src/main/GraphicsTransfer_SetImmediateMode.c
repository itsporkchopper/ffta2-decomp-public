#include "types.h"
typedef struct { u32 a, immediateMode; } GraphicsTransferModeAccess;
extern GraphicsTransferModeAccess gGraphicsTransferState;
void GraphicsTransfer_SetImmediateMode(u32 mode)
{
    gGraphicsTransferState.immediateMode = mode;
}
