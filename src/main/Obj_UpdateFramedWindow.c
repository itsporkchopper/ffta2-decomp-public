#include "types.h"

typedef struct O {
    u8 pad0[0x194];
    s16 h194;
    u8 pad196[0x1a0 - 0x196];
    s32 f1a0;
    s32 f1a4;
    s32 f1a8;
    u8 pad1ac[0x270 - 0x1ac];
    u32 pad_b : 1;
    u32 b1 : 1;
    u8 pad274[0x380 - 0x274];
    s32 f380;
    s32 f384;
} O;
extern void Obj_SetFramedWindowTextVisible(O *o, s32 v);
extern s32 Obj_StepWindowTextAndChoiceState(void *p);
extern void Obj_RequestClose(O *o);
extern void Obj_SetUpdateEnabled(O *o, s32 v);
extern void Obj_SetDrawEnabled(O *o, s32 v);

s32 Obj_UpdateFramedWindow(O *o)
{
    if (o->b1 == 0) return 0;
    if (o->f1a4 == 5) return 0;
    switch (o->f1a0) {
    case 0:
        break;
    case 1:
        o->f1a4 = 1;
        o->h194 -= 1;
        if (o->h194 > 0) break;
        switch (o->f380) {
        case 0:
            o->f1a0 = 2;
            o->f1a4 = 2;
            if (o->f384 == 1) Obj_SetFramedWindowTextVisible(o, 1);
            break;
        case 1:
            if (o->f1a8 >= 0x1000) break;
            o->f1a8 += 0x300;
            if (o->f1a8 < 0x1000) break;
            o->f1a8 = 0x1000;
            o->f1a0 = 2;
            o->f1a4 = 2;
            if (o->f384 == 1) Obj_SetFramedWindowTextVisible(o, 1);
            break;
        }
        break;
    case 2:
        o->f1a4 = 3;
        if (Obj_StepWindowTextAndChoiceState((u8 *)o + 0x274) != 0) {
            o->h194 = 0;
            Obj_RequestClose(o);
        }
        break;
    case 3:
        o->f1a4 = 4;
        o->h194 -= 1;
        if (o->h194 > 0) break;
        Obj_SetFramedWindowTextVisible(o, 0);
        switch (o->f380) {
        case 0:
            Obj_SetUpdateEnabled(o, 0);
            Obj_SetDrawEnabled(o, 0);
            o->f1a4 = 5;
            break;
        case 1:
            if (o->f1a8 <= 0xd6) break;
            o->f1a8 -= 0x300;
            if (o->f1a8 > 0xd6) break;
            o->f1a8 = 0;
            Obj_SetUpdateEnabled(o, 0);
            Obj_SetDrawEnabled(o, 0);
            o->f1a4 = 5;
            break;
        }
        break;
    }
    return 0;
}
