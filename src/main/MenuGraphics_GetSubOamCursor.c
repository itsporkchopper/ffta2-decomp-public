#include "types.h"
typedef struct { u32 f0, f4, f8, fc; u8 f10; } G;
extern G gMenuGraphicsControl;
u8 MenuGraphics_GetSubOamCursor(void)
{
    return gMenuGraphicsControl.f10;
}
