#include "types.h"

void Color_MultiplyRgbaBytes(u8 *out, u8 *a, u8 *b)
{
    out[0] = ((s16)a[0] * (s16)b[0]) >> 4;
    out[1] = ((s16)a[1] * (s16)b[1]) >> 4;
    out[2] = ((s16)a[2] * (s16)b[2]) >> 4;
    out[3] = ((s16)a[3] * (s16)b[3]) >> 4;
    if (out[0] > 0x1f) out[0] = 0x1f;
    if (out[1] > 0x1f) out[1] = 0x1f;
    if (out[2] > 0x1f) out[2] = 0x1f;
    if (out[3] > 0x1f) out[3] = 0x1f;
}
