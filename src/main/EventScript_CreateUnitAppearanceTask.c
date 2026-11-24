#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 pad2; u8 fd; u8 pad3[0x18]; u8 f26, f27, f28, f29; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern R *EventScript_CreateTask(u32 a, void *b, s32 c, u32 *d);
extern void EventScript_UpdateUnitAppearanceTask(void);
R *EventScript_CreateUnitAppearanceTask(u32 *a, u32 b, u8 c, u8 d, u8 e, u8 f)
{
    R *r = EventScript_CreateTask(0x2c, EventScript_UpdateUnitAppearanceTask, *(s16 *)a[1], a);
    O *o = r->o;
    o->f8 = b;
    o->fd = 0;
    o->f26 = c;
    o->f27 = d;
    o->f28 = e;
    o->f29 = f;
    return r;
}
