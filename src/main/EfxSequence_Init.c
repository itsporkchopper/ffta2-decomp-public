#include "types.h"

typedef struct {
    u8 pad[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s8 b0 : 1;
    s8 b1 : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    u8 f6d;
    u8 f6e;
    u8 pad6f;
    s32 f70;
    s32 f74;
} O;
typedef struct {
    u8 pad[9];
    u8 f9;
    u8 pad2[0xc];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad3[3];
    s16 h1a;
    u8 pad4[0xa];
    s16 h26;
    u8 pad5[2];
    s16 h2a;
} S;
extern struct { u8 pad[0x1fc]; s32 f1fc; } *gEfxCurrentInstance;
extern void MI_CpuFill8(void *, s32, s32);

void EfxSequence_Init(O *o, S *s)
{
    s32 i;
    MI_CpuFill8(o, 0, 0x78);
    o->f60 = s;
    o->f64 = 0;
    o->f68 = 0;
    o->b1 = 0;
    o->b2 = 0;
    o->f6d = 0;
    o->f6e = 1;
    gEfxCurrentInstance->f1fc = 0;
    o->b0 = 0;
    if (s->b0 && s->f9 != 0) o->b0 = 1;
    if (s->b1) {
        o->f70 = s->h2a - s->h26;
    } else {
        o->f70 = s->h26 - s->h1a;
    }
    if (o->f70 < 0) o->f70 = 0;
    o->f74 = 0;
    i = 0;
    goto cond;
body:
    ((s32 *)o)[i] = 0;
    i++;
cond:
    if (i < 0x18) goto body;
}
