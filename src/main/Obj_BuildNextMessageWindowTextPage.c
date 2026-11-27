#include "types.h"

typedef struct O {
    u8 pad0[0x274];
    u8 sub[4];
    s16 h278;
    u8 pad27a[2];
    s32 f27c;
    s32 f280;
} O;
extern void Obj_BuildWindowTextPage(O *o, void *sub, s32 a, s32 b, s32 c, s32 d);
extern void Obj_ResetMessageMarkerBouncePhase(void);

void Obj_BuildNextMessageWindowTextPage(O *o)
{
    s32 d = o->f280;
    Obj_BuildWindowTextPage(o, o->sub, d, o->h278 - (d - o->f27c), 0, 0);
    Obj_ResetMessageMarkerBouncePhase();
}
