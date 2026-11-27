#include "types.h"
typedef struct { u8 pad[13]; u8 fd; u8 pad2[0x4a]; u16 f58; u16 f5a; u16 f5c; u16 f5e; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern R *EventScript_CreateTask(u32 a, void *b, s32 c, u32 *d);
extern void EventScript_UpdateEffectPositionOffsetTask(void);
R *EventScript_CreateEffectPositionOffsetTask(u32 *a, u8 *b)
{
    R *r = EventScript_CreateTask(0x60, EventScript_UpdateEffectPositionOffsetTask, *(s16 *)a[1], a);
    O *o = r->o;
    o->fd = 0;
    o->f58 = b[2] | (b[3] << 8);
    o->f5a = b[4] | (b[5] << 8);
    o->f5c = b[6] | (b[7] << 8);
    o->f5e = b[8] | (b[9] << 8);
    return r;
}
