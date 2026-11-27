#include "types.h"
typedef struct { u8 pad[13]; u8 fd; u8 pad2[0x36]; u8 f44, f45, f46, f47, f48, f49, f4a, f4b, f4c, f4d; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern R *EventScript_CreateTask(u32 a, void *b, s32 c, u32 *d);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 EventScript_ResolvePlacementTemplateIndex(void);
extern u32 EventScript_GetEntryDataHeaderValue(u32 a);
extern void EventScript_UpdateUnitEntranceTask(void);
R *EventScript_CreateUnitEntranceTask(u32 *a, u8 *b)
{
    R *r = EventScript_CreateTask(0x50, EventScript_UpdateUnitEntranceTask, *(s16 *)a[1], a);
    O *o = r->o;
    u32 v;
    o->fd = 0;
    o->f44 = b[2];
    v = b[3];
    if (v >= 0xc4) SaveData_GetByteVariable(v);
    v = EventScript_ResolvePlacementTemplateIndex();
    o->f45 = v;
    if ((v & 0xff) == 0xff) o->f45 = 0;
    o->f46 = b[4];
    o->f47 = b[5];
    o->f48 = b[6];
    o->f49 = b[7];
    o->f4c = b[8] & 1;
    o->f4b = (b[8] >> 1) & 1;
    if ((u8)((b[8] >> 2) & 1)) o->f4d = b[9] | 0x80;
    if (o->f46 >= 0xc4) o->f46 = SaveData_GetByteVariable(o->f46);
    if (o->f47 >= 0xc4) o->f47 = SaveData_GetByteVariable(o->f47);
    if (o->f48 >= 0xc4) o->f48 = SaveData_GetByteVariable(o->f48);
    if (o->f49 >= 0xc4) o->f49 = SaveData_GetByteVariable(o->f49);
    v = EventScript_GetEntryDataHeaderValue(2) & 0xff;
    if (o->f45 > (s32)v - 1) o->f45 = v - 1;
    return r;
}
