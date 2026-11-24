#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 pad2; u8 fd; u8 pad3[2]; s16 e0; u8 e0pad[0x14]; u8 f26, f27, f28, f29; } O;
typedef struct { u32 pad; u32 pad2; O *o; } S;
extern s32 EventScript_GetUnitAppearanceValue(u32 a, u32 b);
extern void EventScript_SetUnitAppearance(u32 a, u32 b, u32 c);
extern void LineStepper_Init(void *p, s32 a, s32 b, s32 c, s32 d);
extern void LineStepper_Step(void *p);
extern s32 LineStepper_IsDone(void *p);
extern void EventScript_FinalizeTaskContext(S *s);
void EventScript_UpdateUnitAppearanceTask(S *s)
{
    O *o = s->o;
    if (o == 0) return;
    switch (o->fd) {
    case 0: {
        s32 v = o->f27;
        if (v == 0xff) v = EventScript_GetUnitAppearanceValue(o->f8, o->f26);
        LineStepper_Init(&o->e0, v, 0, o->f28, o->f29);
        o->fd = 1;
        break;
    }
    case 1:
        LineStepper_Step(&o->e0);
        EventScript_SetUnitAppearance(o->f8, o->f26, o->e0 & 0xff);
        if (LineStepper_IsDone(&o->e0) != 0) o->fd = 2;
        break;
    case 2:
        EventScript_FinalizeTaskContext(s);
        break;
    }
}
