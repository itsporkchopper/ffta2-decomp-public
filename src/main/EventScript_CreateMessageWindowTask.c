#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 pad2[1]; u8 fd; u8 pad3[2]; u16 f10; u8 f12, f13, f14, f15, f16, f17, f18, pad4, f1a; } O;
typedef struct { u8 pad[8]; O *o; } R;
typedef struct { s16 *p; } Q;
extern R *EventScript_CreateTask(u32 a, void *b, s32 c, u32 *d);
extern void EventScript_UpdateMessageWindowTask(void);
R *EventScript_CreateMessageWindowTask(u32 *a, u8 *b)
{
    R *r = EventScript_CreateTask(0x1c, EventScript_UpdateMessageWindowTask, *(s16 *)a[1], a);
    O *o = r->o;
    o->fd = 0;
    o->f10 = b[2] | (b[3] << 8);
    o->f12 = b[4] & 3;
    o->f1a = (b[4] >> 3) & 1;
    o->f16 = (b[4] >> 4) & 1;
    o->f17 = (b[4] >> 5) & 1;
    o->f15 = (b[4] >> 6) & 1;
    o->f18 = (b[4] >> 7) & 1;
    o->f13 = 0;
    o->f14 = b[6];
    return r;
}
