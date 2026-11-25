#include "types.h"

typedef struct { u32 f0; u16 f4; u16 pad6; u16 f8_0 : 8; u16 f8_9 : 1; u8 pad[0x12]; u8 f1c[0xc]; u8 f28[1]; } P;

extern s32 func_0206cb50(s32 a, s32 b, s32 c, void *d, void *e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l);

s32 BattleVisual_ApplyUnitVisualStateRecord(s32 a, s32 b, s32 c, P *p, u32 p5, u32 p6, u32 p7, u16 p8) {
    return func_0206cb50(a, b, c, p->f28, p->f1c, p->f4, p->f0, p7, p8, p5, p->f8_9, p6);
}
