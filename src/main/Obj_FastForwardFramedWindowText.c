#include "types.h"

typedef struct E { u16 cnt : 10; u16 mid : 5; u16 on : 1; u16 pad; } E;
typedef struct P {
    u8 pad0[0x1c];
    s32 f1c;
} P;
typedef struct P2 { u8 pad0[0x148]; u32 pad_b : 3; u32 b3 : 1; } P2;
typedef struct O { u8 pad0[0x300]; s16 pad300[0x54 / 2]; s16 ids[10]; } O;
extern P *TextObject_FindById(s32 id);

#pragma opt_strength_reduction off
#pragma opt_propagation off
void Obj_FastForwardFramedWindowText(O *o)
{
    u32 i = 0;
    goto cond;
body:
    if (o->ids[i] != -1) {
        P *p = TextObject_FindById(o->ids[i]);
        if (p != 0) {
            s32 j;
            if (p->f1c != 0) p->f1c = 0;
            j = 0;
            goto jc;
        jb:
            {
                E *e = (E *)((u8 *)p + 0x26 + j * 4);
                j++;
                if (e->cnt > 1) e->cnt = 1;
            }
        jc:
            if (((E *)((u8 *)p + 0x26 + j * 4))->on == 1) goto jb;
            ((P2 *)p)->b3 = 0;
        }
    }
    i++;
cond:
    if (i < 10) goto body;
}
