#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 pad2; u8 fd; u8 pad3[2]; u32 f10; u8 pad4[0x38]; u8 f4c, f4d, f4e, f4f; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern R *EventScript_CreateTask(u32 a, void *b, s32 c, u32 *d);
extern u32 Unit_ResolveSelector(u32 a);
extern u8 Unit_GetDirection(u32 a);
extern void EventScript_UpdateUnitRemovalTask(void);
R *EventScript_CreateUnitRemovalTask(u32 *a, u8 *b)
{
    R *r = EventScript_CreateTask(0x50, EventScript_UpdateUnitRemovalTask, *(s16 *)a[1], a);
    O *o = r->o;
    u32 v = Unit_ResolveSelector(b[2]);
    o->f8 = v;
    o->fd = 0;
    o->f4c = b[3];
    o->f10 = 0;
    o->f4d = b[4];
    o->f4f = 0;
    if (o->f4c == 0x1f) {
        o->f4c = Unit_GetDirection(v);
    } else if (o->f4c == 0x20) {
        o->f4f = 1;
        o->f4c = Unit_GetDirection(v);
    }
    return r;
}
