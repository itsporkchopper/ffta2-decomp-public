#include "types.h"
typedef struct { u8 pad[13]; u8 fd; u8 pad2[2]; u16 f10; u16 f12; u8 f14; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern R *EventScript_CreateTask(u32 a, void *b, s32 c, u32 *d);
extern void EventScript_UpdateArgumentMessageWindowTask(void);
R *EventScript_CreateArgumentMessageWindowTask(u32 *a, u8 *b)
{
    R *r = EventScript_CreateTask(0x18, EventScript_UpdateArgumentMessageWindowTask, *(s16 *)a[1], a);
    O *o = r->o;
    o->fd = 0;
    o->f10 = b[2];
    o->f12 = b[3] | (b[4] << 8);
    o->f14 = b[5];
    return r;
}
