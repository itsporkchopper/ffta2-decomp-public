#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 pad2[1]; u8 fd; u8 pad3[2]; u8 e0[0x16]; u8 e1[0x16]; u8 e2[0x16]; u32 f54; s16 f58; s16 f5a; s16 f5c; s16 f5e; } O;
typedef struct { u32 pad; u32 pad2; O *o; } S;
extern void Efx_GetCurrentResourcePositionOffset(s16 *a, s16 *b, s16 *c);
extern void Efx_SetCurrentResourcePositionOffset(s32 a, s32 b, s32 c);
extern void LineStepper_Init(void *p, s32 a, s32 b, s32 c, s32 d);
extern void LineStepper_Step(void *p);
extern s32 LineStepper_IsDone(void *p);
extern void EventScript_FinalizeTaskContext(S *s);
void EventScript_UpdateEffectPositionOffsetTask(S *s)
{
    O *o = s->o;
    s16 x, y, z;
    if (o == 0) return;
    switch (o->fd) {
    case 0: {
        s16 tx, ty, tz;
        s16 d;
        Efx_GetCurrentResourcePositionOffset(&x, &y, &z);
        ty = y + o->f5a;
        tz = z + o->f5c;
        d = o->f5e;
        tx = x + o->f58;
        LineStepper_Init(o->e0, x, 0, tx, d);
        LineStepper_Init(o->e1, y, 0, ty, d);
        LineStepper_Init(o->e2, z, 0, tz, d);
        o->fd = 1;
        break;
    }
    case 1:
        LineStepper_Step(o->e0);
        LineStepper_Step(o->e1);
        LineStepper_Step(o->e2);
        Efx_SetCurrentResourcePositionOffset(*(s16 *)o->e0, *(s16 *)o->e1, *(s16 *)o->e2);
        if (LineStepper_IsDone(o->e0) == 0) return;
        if (LineStepper_IsDone(o->e1) == 0) return;
        if (LineStepper_IsDone(o->e2) != 0) o->fd = 2;
        break;
    case 2:
        EventScript_FinalizeTaskContext(s);
        break;
    }
}
