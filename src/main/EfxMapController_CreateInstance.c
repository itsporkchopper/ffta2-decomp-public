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
extern s32 EfxMapController_GetStatus(void);
extern s32 EfxMap_CreateInstance(u32, u32, u32, u32);
extern void Map_SetRectangleCutoutsEnabled(u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern s32 Map_GetRectangleCutoutCount(void);
extern u32 Mem_AllocSigned(u32, u32);
extern void MI_CpuFill8(u32, u32, u32);

s32 EfxMapController_CreateInstance(void)
{
    s32 r = 0;

    if (gEfxMapController.b != 0) {
        if (EfxMapController_GetStatus() == 3) {
            return r;
        }
        gEfxMapController.c = 0;
        r = EfxMap_CreateInstance(0, 0, 0, gEfxMapController.b);
    }
    Map_SetRectangleCutoutsEnabled(1);
    if (Map_HasActiveRectangleCutouts() != 0 && Map_GetRectangleCutoutCount() != 0) {
        gEfxMapController.e = Mem_AllocSigned(3, Map_GetRectangleCutoutCount() << 3);
        MI_CpuFill8(gEfxMapController.e, 0, Map_GetRectangleCutoutCount() << 3);
    }
    return r;
}
