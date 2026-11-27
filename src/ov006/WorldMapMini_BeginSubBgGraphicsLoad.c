#include "types.h"

typedef struct A24 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    s32 f20;
} A24;
typedef struct A28 {
    u8 pad0[0x1c];
    s32 f1c;
    s32 f20;
    u32 f24 : 1;
} A28;
typedef struct G {
    u8 pad0[0x448];
    A24 a1;
    A24 a2;
    A28 a3;
    A28 a4;
    A28 a5;
    A28 a6;
} G;

extern G *gWorldMapMiniRuntimeState;
extern void MI_CpuFill8(void *, u32, u32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);

void WorldMapMini_BeginSubBgGraphicsLoad(s32 a)
{
    A24 *p;
    A28 *q;
    p = &gWorldMapMiniRuntimeState->a1;
    MI_CpuFill8(p, 0, 0x24);
    p->f18 = -1;
    p->f1c = 5;
    p = &gWorldMapMiniRuntimeState->a2;
    MI_CpuFill8(p, 0, 0x24);
    p->f1c = -1;
    q = &gWorldMapMiniRuntimeState->a3;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    gWorldMapMiniRuntimeState->a3.f24 = 1;
    gWorldMapMiniRuntimeState->a3.f20 = a;
    q = &gWorldMapMiniRuntimeState->a4;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    gWorldMapMiniRuntimeState->a4.f24 = 1;
    gWorldMapMiniRuntimeState->a4.f20 = a;
    q = &gWorldMapMiniRuntimeState->a5;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    gWorldMapMiniRuntimeState->a5.f24 = 1;
    gWorldMapMiniRuntimeState->a5.f20 = a;
    q = &gWorldMapMiniRuntimeState->a6;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    gWorldMapMiniRuntimeState->a6.f24 = 1;
    gWorldMapMiniRuntimeState->a6.f20 = a;
    MenuGraphics_BeginResourceLoad(&gWorldMapMiniRuntimeState->a1, 0x50, 2);
    MenuGraphics_BeginResourceLoad(&gWorldMapMiniRuntimeState->a2, 0x4f, 2);
    MenuGraphics_BeginResourceLoad(&gWorldMapMiniRuntimeState->a3, 0x54, 2);
    MenuGraphics_BeginResourceLoad(&gWorldMapMiniRuntimeState->a4, 0x55, 2);
    MenuGraphics_BeginResourceLoad(&gWorldMapMiniRuntimeState->a5, 0x56, 2);
    MenuGraphics_BeginResourceLoad(&gWorldMapMiniRuntimeState->a6, 0x53, 2);
}
