#include "types.h"

typedef struct { u8 pad[0x4c]; u32 f4c; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct {
    u32 pad0[4];
    u32 f10;
    u16 h14;
    u16 h16;
    u16 h18;
    u8 pad1a[0x30 - 0x1a];
    u32 f30;
    u32 f34;
    u8 pad38[6];
    u8 b3e;
    u8 pad3f[5];
    u16 h44;
    u8 pad46[0x54 - 0x46];
} E;
typedef struct {
    u8 pad[0x2c];
    u32 f2c;
    u16 h30;
    u16 h32;
    u16 h34;
    u8 pad36[0x4c - 0x36];
    u32 f4c;
    u32 f50;
    u8 pad54[6];
    u8 b5a;
    u8 pad5b[5];
    u16 h60;
    u8 pad62[0x74 - 0x62];
    N *f74;
} O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a4]; u32 f5a4; O *f5a8; E *f5ac; N **f5b0; } W;

extern const s8 gUnitSixTileFootprintOffsets[];
extern void SpriteAnim_SetLayerPaletteAddress(u32, I *, u32, u32);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
void UnitActorManager_UpdateProjectionCopies(W *w)
{
    O *o;
    E *e;
    s32 i;
    const s8 *tab;
    if (w->f5ac == 0 || (o = w->f5a8) == 0) return;
    i = 0;
    tab = gUnitSixTileFootprintOffsets;
    goto cond;
body:
    e = (E *)((u8 *)w->f5ac + i * 0x54);
    { u16 a = o->h30; u16 b = o->h32; e->h14 = a; e->h16 = b; }
    e->h18 = o->h34;
    ((E *)((u8 *)w->f5ac + i * 0x54))->f30 = o->f4c;
    ((E *)((u8 *)w->f5ac + i * 0x54))->f34 = o->f50;
    ((E *)((u8 *)w->f5ac + i * 0x54))->b3e = o->b5a;
    ((E *)((u8 *)w->f5ac + i * 0x54))->h44 = o->h60;
    *(s16 *)((u8 *)w->f5ac + 0x14 + i * 0x54) += tab[i * 2] << 5;
    *(s16 *)((u8 *)w->f5ac + 0x18 + i * 0x54) += tab[i * 2 + 1] << 5;
    ((E *)((u8 *)w->f5ac + i * 0x54))->f10 = o->f2c;
    if (o->f74 != 0 && w->f5b0[i] != 0) {
        SpriteAnim_SetLayerPaletteAddress(w->f5a4, w->f5b0[i]->p10, 0, o->f74->p10->f4c);
    }
    i++;
cond:
    if (i < 5) goto body;
}
