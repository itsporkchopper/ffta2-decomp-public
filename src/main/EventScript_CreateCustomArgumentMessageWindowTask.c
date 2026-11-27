#include "types.h"
typedef struct { u8 pad[13]; u8 fd; u8 pad2[2]; u16 f10; u16 f12; u8 f14; u8 pad3; u16 f16; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern R *EventScript_CreateTask(u32 a, void *b, s32 c, u32 *d);
extern void EventScript_UpdateArgumentMessageWindowTask(void);
R *EventScript_CreateCustomArgumentMessageWindowTask(u32 *a, u8 *b)
{
    R *r = EventScript_CreateTask(0x18, EventScript_UpdateArgumentMessageWindowTask, *(s16 *)a[1], a);
    O *o = r->o;
    o->fd = 0;
    o->f10 = 0x400;
    o->f12 = b[2] | (b[3] << 8);
    o->f14 = b[6];
    o->f16 = b[4] | (b[5] << 8);
    return r;
}
