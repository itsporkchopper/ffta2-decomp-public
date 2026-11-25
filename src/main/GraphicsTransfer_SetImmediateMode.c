#include "types.h"
typedef struct { u32 a, b; } G;
extern G gGraphicsTransferState;
void GraphicsTransfer_SetImmediateMode(u32 v)
{
    gGraphicsTransferState.b = v;
}
