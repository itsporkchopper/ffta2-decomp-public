#include "types.h"
typedef struct { u8 p[0x1a4]; u32 f1a4 : 1; } Q;
typedef struct { u8 p[0x10]; Q *f10; u8 p2[0x1f8]; u32 f20c; u32 f210; } O;
extern u32 EfxElement_InitializeCommonState(void);
extern void DualScreen3D_InitRenderState(void);
extern void EfxElement_UpdateDualScreen3DState(O *);
BOOL EfxElement_InitializeDualScreen3D(O *o)
{
    if (EfxElement_InitializeCommonState() == 0) return 0;
    if (o->f10->f1a4 == 0) DualScreen3D_InitRenderState();
    o->f20c = 0;
    o->f210 = 0;
    EfxElement_UpdateDualScreen3DState(o);
    return 1;
}
