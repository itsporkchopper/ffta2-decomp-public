#include "types.h"
typedef struct { u8 p[0xac]; s32 fac; u8 b0, b1, b2; } S;
typedef struct { u8 p[0x24]; s32 f24, f28, f2c; u16 h30; } M;
extern void MTX_Identity33_(void);
extern void MTX_Scale33_(void *, s32, s32, s32);
extern u16 Color_PackAlphaModulatedBgr555(void *);
void Map_BuildLayerRenderState(M *m, S *s)
{
    MTX_Identity33_();
    MTX_Scale33_(m, 0x1000, 0x1000, 0x80000);
    m->f24 = 0;
    m->f28 = 0;
    m->f2c = 0;
    if (s->fac == 0) {
        m->h30 = Color_PackAlphaModulatedBgr555(&s->b0);
        return;
    }
    m->h30 = s->b0 | (s->b1 << 5) | (s->b2 << 10);
}
