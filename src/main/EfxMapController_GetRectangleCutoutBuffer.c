#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32 d;
    u32 e;
} G;

extern G gEfxMapController;

u32 EfxMapController_GetRectangleCutoutBuffer(void)
{
    return gEfxMapController.e;
}
