#include "types.h"
extern struct { u32 p[5]; u32 f14; u32 f18; } gDualScreen3D;
extern u32 gDualScreen3DEffectStatus;
extern void DualScreen3D_RunEffectTask(void);
extern void Task_Create(u32, void *, u32, u32);
extern void DualScreen3D_InitRenderState(void);
extern void Bg_SetSubScrollEnabled(u32, u32);
void DualScreen3D_StartEffectTask(void)
{
    gDualScreen3D.f18 = 1;
    gDualScreen3D.f14 = 0;
    gDualScreen3DEffectStatus = 3;
    Task_Create(3, DualScreen3D_RunEffectTask, 0x4000, 0xae);
    DualScreen3D_InitRenderState();
    Bg_SetSubScrollEnabled(2, 0);
    Bg_SetSubScrollEnabled(3, 0);
}
