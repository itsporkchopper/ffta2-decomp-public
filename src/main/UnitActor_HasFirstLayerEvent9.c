#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct { u8 pad[0x74]; N *f74; u8 pad2[0x60]; u16 fda; } O;

extern u32 UnitActor_CollectFirstLayerAnimationEvents(s16 *, O *);

u32 UnitActor_HasFirstLayerEvent9(O *o)
{
    s16 buf[16];
    s32 i;
    s32 n = UnitActor_CollectFirstLayerAnimationEvents(buf, o);
    i = 0;
    goto cond;
body:
    if (buf[i] == 9) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
