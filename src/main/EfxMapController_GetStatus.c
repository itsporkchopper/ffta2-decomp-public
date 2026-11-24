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
extern u32 EfxMap_GetHandleStatus(u32);

u32 EfxMapController_GetStatus(void)
{
    return EfxMap_GetHandleStatus(gEfxMapController.b);
}
