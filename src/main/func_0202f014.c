#include "types.h"

typedef struct E { u8 pad[0x222]; u8 k; u8 k2; u8 pad2[0x226 - 0x224]; u16 h; } E;
typedef struct S { u8 pad0[0xc]; E *e; u8 pad1[0x40 - 0x10]; s32 a40, a44, a48; u8 pad2[0x50 - 0x4c]; s32 a50, a54, a58; } S;
typedef struct O { u8 pad[0x6c]; s32 f6c, f70, f74, pad78, f7c, f80, f84; u8 pad2[0xec - 0x88]; E *fec; } O;

extern void func_0202c22c(O *o, s32 t);
extern void func_0202c3f4(O *o, s32 t);
extern void func_0202c714(O *o, s32 t);
extern void func_0202ca30(O *o, s32 t);
extern void func_0202ced4(O *o, s32 t);
extern void func_0202d250(O *o, s32 t);
extern void func_0202d574(O *o, s32 t);
extern void func_0202d890(O *o, s32 t);

void func_0202f014(O *o, s32 t, S *s)
{
    if (o->fec == 0) return;
    switch (o->fec->k) {
    case 0:
        o->f6c = 0;
        o->f70 = 0;
        o->f74 = 0;
        o->f7c = 0;
        o->f80 = 0;
        o->f84 = 0;
        break;
    case 1: func_0202c22c(o, t); break;
    case 2: func_0202c3f4(o, t); break;
    case 3: func_0202c714(o, t); break;
    case 4: func_0202ca30(o, t); break;
    case 5: func_0202ced4(o, t); break;
    case 6: func_0202d250(o, t); break;
    case 7: func_0202d574(o, t); break;
    case 8: func_0202d890(o, t); break;
    }
    if (s == 0) return;
    switch (o->fec->k2) {
    case 0:
    L0:
        o->f6c += s->a50;
        o->f70 += s->a54;
        o->f74 += s->a58;
        return;
    case 2:
        if (o->fec->h != s->e->h) goto L0;
        o->f6c += s->a40;
        o->f70 += s->a44;
        o->f74 += s->a48;
        return;
    case 7:
        o->f6c += s->a40;
        o->f70 += s->a44;
        o->f74 += s->a48;
        return;
    }
}
