#include "types.h"
typedef struct { u8 p[0x6c]; u8 f6c; u8 p2[0x80 - 0x6d]; } E;
typedef struct { u8 p0[0x10]; E *e; u8 p1[0x1c-0x14]; u16 n; u8 p2[2]; s32 f20; } O;
extern s32 FX_ModS32();
E *Efx_GetSpriteFrameByIndex(O *o, s32 idx, s32 mode) {
    s32 cnt = 0;
    s32 i;
    switch (mode) {
    case 0:
        if (idx >= o->f20) idx = o->f20 - 1;
        break;
    case 1:
        if (idx >= o->f20) idx = FX_ModS32(idx, o->f20);
        break;
    case 2:
        if (idx > o->n) return 0;
        break;
    default:
        goto fin;
    }
    i = 0;
    goto cond;
body:
    if (o->e[i].f6c & 1) {
        if (cnt == idx) return &o->e[i];
        cnt++;
    }
    i++;
cond:
    if (i < ((volatile O *)o)->n) goto body;
    return 0;
fin:
    return 0;
}
