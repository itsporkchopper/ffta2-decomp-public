#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 pad2; u8 fd; u8 pad3[0x46]; u32 f54; u16 f58; u16 f5a; u16 f5c; u16 f5e; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern R *EventScript_CreateTask(u32 a, void *b, s32 c, u32 *d);
extern u32 Unit_ResolveSelector(u32 a);
extern void EventScript_UpdateUnitPositionTask(void);
R *EventScript_CreateUnitPositionTask(u32 *a, u8 *b)
{
    R *r = EventScript_CreateTask(0x60, EventScript_UpdateUnitPositionTask, *(s16 *)a[1], a);
    O *o = r->o;
    o->f8 = Unit_ResolveSelector(b[2]);
    o->fd = 0;
    o->f58 = b[3] | (b[4] << 8);
    o->f5a = b[5] | (b[6] << 8);
    o->f5c = b[7] | (b[8] << 8);
    o->f54 = b[9];
    o->f5e = b[10] | (b[11] << 8);
    return r;
}
