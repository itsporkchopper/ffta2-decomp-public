#include "types.h"

typedef struct {
    u8 pad0[0xdc];
    void *fdc;
    void *fe0;
    u8 pade4[0x160 - 0xe4];
    void *f160;
    u8 pad164[0x1c4 - 0x164];
    struct { u8 pad[0x10]; u32 f10; } *tab[16];
    u8 pad204[0x8360 - 0x204];
    void *f8360;
    void *f8364;
    void *f8368;
    void *f836c;
    void *f8370;
} G;

extern G *gWorldMap;
extern void UiObj_RequestDestroy(void *);
extern void Mem_Free(void *);
extern void UiTexture_Release(void *);
extern void Efx_RequestHandleRelease(u32);
extern void WorldMap_DestroyNodeLabel(s32);
extern void WorldMap_ReleaseNodeStateEffects(void);

void WorldMap_UnloadArea(void)
{
    s32 i;
    s32 z;

    if (gWorldMap->f160 != 0) {
        UiObj_RequestDestroy(gWorldMap->f160);
        gWorldMap->f160 = 0;
    }
    if (gWorldMap->fe0 != 0) {
        Mem_Free(gWorldMap->fe0);
        gWorldMap->fe0 = 0;
    }
    if (gWorldMap->f8370 != 0) {
        Mem_Free(gWorldMap->f8370);
        gWorldMap->f8370 = 0;
    }
    WorldMap_DestroyNodeLabel(0);
    if (gWorldMap->f8368 != 0) {
        UiTexture_Release(gWorldMap->f8368);
        gWorldMap->f8368 = 0;
    }
    if (gWorldMap->fdc != 0) {
        Mem_Free(gWorldMap->fdc);
        gWorldMap->fdc = 0;
    }
    i = 0;
    z = i;
    goto cond;
body:
    if (gWorldMap->tab[i] != 0) {
        Efx_RequestHandleRelease(gWorldMap->tab[i]->f10);
        *(u16 *)gWorldMap->tab[i] = z;
        gWorldMap->tab[i] = (void *)z;
    }
    i++;
cond:
    if (i < 0x10) goto body;
    WorldMap_ReleaseNodeStateEffects();
    if (gWorldMap->f8360 != 0) {
        Mem_Free(gWorldMap->f8360);
        gWorldMap->f8360 = 0;
    }
}
