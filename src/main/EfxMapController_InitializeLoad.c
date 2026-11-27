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
extern void ResourceHeap_InitExternalRegion(u32);
extern u32 EfxMap_CreateLoadRequest(u32);

void EfxMapController_InitializeLoad(u32 a, u32 b)
{
    gEfxMapController.a = a;
    ResourceHeap_InitExternalRegion(b);
    gEfxMapController.b = EfxMap_CreateLoadRequest(gEfxMapController.a);
    gEfxMapController.c = 0;
    gEfxMapController.d = 0;
}
