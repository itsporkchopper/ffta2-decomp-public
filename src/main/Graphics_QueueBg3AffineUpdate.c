#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
extern u8 *gGraphicsTransferState;
void Graphics_QueueBg3AffineUpdate(V4 v, s16 a, s16 b, s16 c, s16 d)
{
    if (gGraphicsTransferState == 0) return;
    gGraphicsTransferState[0x1212] = 1;
    *(V4 *)(gGraphicsTransferState + 0x1214) = v;
    *(s16 *)(gGraphicsTransferState + 0x1224) = a;
    *(s16 *)(gGraphicsTransferState + 0x1226) = b;
    *(s16 *)(gGraphicsTransferState + 0x1228) = c;
    *(s16 *)(gGraphicsTransferState + 0x122a) = d;
}
