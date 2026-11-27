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
extern u32 EfxMap_CreateLoadRequest(u32);
extern s32 EfxMapController_GetStatus(void);
extern s32 EfxMap_CreateInstance(u32, u32, u32, u32);
extern void EfxMap_StartSequence(u32, u32);

void EfxMapController_LoadAndStartSequenceTask(G *g)
{
    gEfxMapController.b = EfxMap_CreateLoadRequest(gEfxMapController.a);
    goto cond;
body:
    ((void (*)(u32))g->d)(1);
cond:
    if (EfxMapController_GetStatus() != 2) goto body;
    if (EfxMap_CreateInstance(0, 0, 0, gEfxMapController.b) != 0) {
        EfxMap_StartSequence(gEfxMapController.b, gEfxMapController.c);
    }
}
