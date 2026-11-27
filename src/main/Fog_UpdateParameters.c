#include "types.h"
typedef struct N { struct N *next; } N;
typedef struct { u8 p[0xa4]; u8 fa4; } R;
typedef struct {
    u8 p0[0x10];
    R *f10;
    u8 p14[0x14];
    u32 f28;
    u8 p2c[0x1cc];
    struct { u8 r, g, b, a; } c;
    s32 f1fc;
} O;
extern u32 gFogDensityTable[];
extern u32 Curve_EvaluateColorChannels(void *p, u32 v);
extern s32 Curve_EvaluateChannel(void *p, u32 v);
extern void G3X_SetFogTable(void *p);
extern void Map_SetLayerFogEnabled(s32 a, s32 b);
extern u8 *Battle_GetContext(void);
extern void UnitActor_SetFogEnabled(N *n, s32 v);
static inline void setfog(u16 rgb, s32 a)
{
    *(vu32 *)0x4000358 = (u32)(rgb | (a << 16));
}
void Fog_UpdateParameters(O *o)
{
    R *r = o->f10;
    volatile u32 sv;
    u32 col;
    u32 t;
    u8 i;
    N *n;
    s32 v;
    s32 x;
    u16 rgb;

    col = Curve_EvaluateColorChannels((u8 *)r + 0x50, o->f28);
    *(u32 *)&o->c = col;
    sv = col;
    o->c.r <<= 1;
    if (o->c.r > 0x1f) {
        o->c.r = 0x1f;
    }
    o->c.g <<= 1;
    if (o->c.g > 0x1f) {
        o->c.g = 0x1f;
    }
    o->c.b <<= 1;
    if (o->c.b > 0x1f) {
        o->c.b = 0x1f;
    }
    rgb = (o->c.r | (o->c.g << 5) | (o->c.b << 10));
    o->c.a <<= 1;
    if (o->c.a > 0x1f) {
        o->c.a = 0x1f;
    }
    setfog(rgb, o->c.a);
    o->f1fc = Curve_EvaluateChannel((u8 *)r + 0x94, o->f28);
    o->f1fc >>= 12;
    if (o->f1fc > 0x7f) {
        o->f1fc = 0x7f;
    }
    i = 0;
    goto c;
b:
    v = o->f1fc;
    gFogDensityTable[i] = v | (v << 8) | (v << 16) | (v << 24);
    i++;
c:
    if (i < 8) goto b;
    G3X_SetFogTable(gFogDensityTable);
    if (r->fa4 & 1) {
        Map_SetLayerFogEnabled(0, 1);
    } else {
        Map_SetLayerFogEnabled(0, 0);
    }
    if (r->fa4 & 2) {
        Map_SetLayerFogEnabled(2, 1);
    } else {
        Map_SetLayerFogEnabled(2, 0);
    }
    if (r->fa4 & 4) {
        Map_SetLayerFogEnabled(1, 1);
    } else {
        Map_SetLayerFogEnabled(1, 0);
    }
    if (r->fa4 & 8) {
        n = *(N **)(Battle_GetContext() + 0xc358);
        v = 1;
        goto c2;
    b2:
        UnitActor_SetFogEnabled(n, v);
        n = n->next;
    c2:
        if (n != 0) goto b2;
        return;
    }
    n = *(N **)(Battle_GetContext() + 0xc358);
    v = 0;
    goto c3;
b3:
    UnitActor_SetFogEnabled(n, v);
    n = n->next;
c3:
    if (n != 0) goto b3;
}
