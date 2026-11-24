#include "types.h"
typedef struct { u16 h0; u16 p2; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G gDualScreen3D;
extern void func_020423a0(u32);
void func_020f9c7c(void)
{
    if (gDualScreen3D.fc != 0) {
        func_020423a0(gDualScreen3D.fc);
    }
    gDualScreen3D.fc = 0;
}
