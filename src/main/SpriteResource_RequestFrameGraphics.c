#include "types.h"
typedef struct { u8 pad[8]; s32 f8; } R;
typedef struct T { u8 pad0[8]; s32 f8; u32 fc; u8 pad1[8]; R *f18; u8 pad2[0x44]; u32 f60; } T;
typedef struct { u8 pad[0xc]; u32 fc; } U;
typedef struct {
    u8 pad[0x3dc4];
    void *f3dc4; u8 pad2[8]; T *f3dd0; u8 pad3[8]; void *(*f3ddc)(u32);
} C;
extern T *List_FindByKey(void *l, u32 k);
extern T *List_Append(void *l, void *n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
T *SpriteResource_RequestFrameGraphics(C *c, u32 a, u32 b, u32 d)
{
    T *r;
    T *t;
    U *u;
    u32 k;
    r = List_FindByKey(c->f3dc4, b | (a << 16) | 0x80000000);
    if (r != 0) {
        r->f8++;
        return 0;
    }
    k = a | 0x80000000;
    r = List_FindByKey(c->f3dd0, k);
    if (r != 0) {
        r->f18->f8++;
        return r;
    }
    t = c->f3ddc(0x78);
    MI_CpuFill8(t, 0, 0x78);
    t->fc = k;
    ((u8 *)t)[0x5f] = 2;
    u = c->f3ddc(0x18);
    MI_CpuFill8(u, 0, 0x18);
    u->fc = b;
    t->f18 = (R *)u;
    t->f60 = d;
    c->f3dd0 = List_Append(c->f3dd0, t);
    return t;
}
