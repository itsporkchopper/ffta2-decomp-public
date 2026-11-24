#include "types.h"
typedef struct { s16 x, y, z; } V3;
typedef struct {
    u8 pad[0x10];
    s16 x, y, z;
    u8 pad16[0xc];
    s16 f22, f24, f26;
    u8 b28, b29;
    u16 pad2a;
    u32 f2c;
    s32 f30, f34;
} E;
typedef struct { u8 pad[0x10]; s32 f10, f14, f18; } P;
typedef struct {
    s32 f0;
    u8 b4;
    s32 f8;
    s32 st;
    s32 one;
    s32 f14;
    s32 f18;
    s32 three;
    s32 f20;
    s32 flag;
    s32 f28;
    s32 st2;
    s32 f30;
} Ob;
typedef struct {
    s16 c[4];
    V3 v[4];
    s32 m[12];
    Ob ob;
    u8 out[0x30];
} L;
extern void Sprite_ApplyDrawTransform(void *out, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern s32 Texture_GetWidthCode(s32 a);
extern s32 Texture_GetHeightCode(s32 a);
extern s32 func_ov000_01ffcf68(void);
extern void func_ov000_01ffb8bc(void *a, void *b, void *c, void *d, void *e, s32 f);
void ItemIconRenderer_DrawInstance(P *p, E *e)
{
    L l;
    s16 z;
    V3 *pv;
    s32 t;
    if ((e->b29 & 1) == 0 || e->b28 == 0) return;
    Sprite_ApplyDrawTransform(l.out, (s16)(e->x + e->f22), (s16)(e->y + 8 + e->f24), (s16)(e->z + e->f26), e->f30, e->f34, e->b29, (u16)e->f2c);
    l.c[0] = 0x7fff;
    l.c[1] = 0x7fff;
    l.c[2] = 0x7fff;
    l.c[3] = 0x7fff;
    t = p->f18;
    l.ob.st = t;
    switch (t) {
    case 0:
        return;
    case 2:
    case 3:
    case 4:
    case 5:
        l.ob.flag = 1;
        break;
    case 1:
    case 6:
    case 7:
        l.ob.flag = 0;
        break;
    }
    l.ob.one = 1;
    l.ob.three = 3;
    l.ob.f20 = 0;
    l.ob.f0 = 0;
    l.ob.b4 = e->b28;
    l.ob.f8 = 0;
    l.ob.st2 = l.ob.st;
    l.ob.f30 = p->f14;
    l.ob.f28 = p->f10;
    l.ob.f14 = Texture_GetWidthCode(0x10);
    l.ob.f18 = Texture_GetHeightCode(0x10);
    z = e->z + e->f26;
    if (e->b29 & 2) {
        l.m[0] = 0xf000;
        l.m[3] = 0xf000;
        l.m[6] = 0xf000 - 0x10000;
        l.m[9] = 0xf000 - 0x10000;
    } else {
        l.m[0] = 0;
        l.m[3] = 0;
        l.m[6] = 0x10000;
        l.m[9] = 0x10000;
    }
    if (e->b29 & 4) {
        l.m[1] = 0xf000;
        l.m[4] = 0xf000 - 0x10000;
        l.m[7] = 0xf000 - 0x10000;
        l.m[10] = 0xf000;
    } else {
        l.m[1] = 0;
        l.m[4] = 0x10000;
        l.m[7] = 0x10000;
        l.m[10] = 0;
    }
    pv = l.v;
    l.v[0].x = -8;
    l.v[0].y = -8;
    l.v[0].z = z;
    pv[1].x = -8;
    pv[1].y = 8;
    pv[1].z = z;
    pv[2].x = 8;
    pv[2].y = 8;
    pv[2].z = z;
    pv[3].x = 8;
    pv[3].y = -8;
    pv[3].z = z;
    func_ov000_01ffb8bc(&l.ob, l.out, l.v, l.c, l.m, func_ov000_01ffcf68());
}
