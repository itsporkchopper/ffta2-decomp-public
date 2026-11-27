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
extern void EfxMap_RequestReleaseThunk(void);
extern void ResourceHeap_ClearExternalRegion(void);
extern void Map_SetRectangleCutoutsEnabled(u32);
extern void Mem_FreeThunk(u32);

void EfxMapController_ReleaseResources(void)
{
    if (gEfxMapController.a == 0 || gEfxMapController.b == 0) {
        return;
    }
    EfxMap_RequestReleaseThunk();
    ResourceHeap_ClearExternalRegion();
    gEfxMapController.b = 0;
    gEfxMapController.c = 0;
    Map_SetRectangleCutoutsEnabled(0);
    if (gEfxMapController.e == 0) {
        return;
    }
    Mem_FreeThunk(gEfxMapController.e);
    gEfxMapController.e = 0;
}
