#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} E;

typedef struct L {
    struct L *next;
} L;

extern struct { u8 pad[0x2b6]; u8 f2b6; u8 p[5]; s32 f2bc; } gGraphicsCurrentScreenFadeValues;
extern E gGraphicsFirstActorPaletteTransformBufferState[];
extern E gGraphicsMapPaletteTransformState[];
extern u32 gGraphicsBackdropPaletteTransformBuffers[];
extern u8 gGraphicsPaletteTransformElapsedSteps[];
extern u8 *Battle_GetContext(void);
extern s32 Graphics_IsPaletteTransformComplete(void);
extern void Mem_FreeAny(u32 a);
extern void UnitActor_SetPaletteUpdatesEnabled(L *l, s32 a);
extern s32 Scene3D_HasWeatherResource(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Graphics_ReleasePaletteTransformBuffers(void)
{
    s32 i;
    E *e;
    L *l;
    E *e2;
    u32 *w;

    l = *(L **)(Battle_GetContext() + 0xc358);
    if (Graphics_IsPaletteTransformComplete() == 0) {
        return;
    }
    i = 0;
    goto c1;
b1:
    e = &gGraphicsFirstActorPaletteTransformBufferState[i];
    if (e->f4) Mem_FreeAny(e->f4);
    if (e->f14) Mem_FreeAny(e->f14);
    if (e->f8) Mem_FreeAny(e->f8);
    if (e->fc) Mem_FreeAny(e->fc);
    if (e->f10) Mem_FreeAny(e->f10);
    if (l != 0) {
        UnitActor_SetPaletteUpdatesEnabled(l, 1);
        l = l->next;
    }
    i++;
c1:
    if (i < gGraphicsCurrentScreenFadeValues.f2b6) goto b1;
    i = 0;
    goto c2;
b2:
    if (i == 1) {
        if (Scene3D_HasWeatherResource() == 0) goto n2;
    }
    e2 = &gGraphicsMapPaletteTransformState[i];
    if (e2->f4) Mem_FreeAny(e2->f4);
    if (e2->f14) Mem_FreeAny(e2->f14);
    if (e2->f8) Mem_FreeAny(e2->f8);
    if (e2->fc) Mem_FreeAny(e2->fc);
    if (e2->f10) Mem_FreeAny(e2->f10);
n2:
    i++;
c2:
    if (i < 2) goto b2;
    w = gGraphicsBackdropPaletteTransformBuffers;
    if (w[0]) Mem_FreeAny(w[0]);
    if (w[1]) Mem_FreeAny(w[1]);
    if (w[2]) Mem_FreeAny(w[2]);
    if (w[3]) Mem_FreeAny(w[3]);
    MI_CpuFill8(gGraphicsPaletteTransformElapsedSteps, 0, 0x2a8);
    gGraphicsCurrentScreenFadeValues.f2bc = -1;
}
