#include "types.h"

typedef struct {
    u16 a;
    u16 cnt : 10;
    u16 mid : 5;
    u16 flag : 1;
} Ent;

typedef struct {
    u8 pad0[0x1c];
    s32 f1c;
    u8 pad20[4];
    Ent e[4];
    u8 pad34[0x148 - 0x34];
    u32 f148_0 : 3;
    u32 f148_3 : 1;
} Obj;

extern void Sound_PlayMenuEffect(s32 n);

#pragma opt_strength_reduction off
void TextObject_UpdateRevealTimers(Obj *o, s32 n)
{
    Ent *p;
    s32 i;
    if (o->f1c != 0) {
        if (n != 0) {
            o->f1c--;
        }
        return;
    }
    i = 0;
    goto cond;
body:
    p = o->e;
    if (p[i].cnt != 0 && n != 0) {
        p[i].cnt = (u16)(p[i].cnt + 0xffff);
        if (p[i].cnt == 0) {
            if (o->f148_3 != 0) {
                Sound_PlayMenuEffect(14);
            }
        }
    }
    i++;
cond:
    if (o->e[i].flag == 1) goto body;
}
