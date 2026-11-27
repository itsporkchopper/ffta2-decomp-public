#include "types.h"
typedef struct {
    u8 p0[0x10]; s16 f10; u8 p1[2]; u16 f14; u8 p2[0x17e]; s16 f194; u8 p3[10]; s32 f1a0; s32 f1a4;
    u8 p4[0xc8]; u32 b0 : 1; u32 b1 : 1; u8 p5[0xe8]; s32 f35c; u8 p6[4]; u32 f364_0 : 1;
} O;
extern s32 Obj_StepWindowTextAndChoiceState(void *p);
extern void Obj_RequestClose(void *o);
extern void Obj_SetMessageWindowTextVisible(void *o, int n);
s32 Obj_UpdateMessageWindow(O *o)
{
    if (o->b1 == 0) return 0;
    switch (o->f1a0) {
    case 0:
        break;
    case 1:
        o->f1a4 = 1;
        o->f194--;
        if (o->f194 > 0) break;
        switch (o->f35c) {
        case 0:
        case 2:
            if (o->f10 >= 0) break;
            o->f10 += 0x18;
            if (o->f10 < 0) break;
            o->f10 = 0;
            o->f1a0 = 2;
            o->f1a4 = 2;
            break;
        case 1:
        case 3:
            if (o->f10 + o->f14 <= 0x100) break;
            o->f10 -= 0x18;
            if (o->f10 + o->f14 > 0x100) break;
            o->f10 = 0x100 - o->f14;
            o->f1a0 = 2;
            o->f1a4 = 2;
            break;
        }
        break;
    case 2:
        o->f1a4 = 3;
        if (Obj_StepWindowTextAndChoiceState((u8 *)o + 0x274) == 0) break;
        if (o->f364_0 != 0) break;
        o->f194 = 0;
        Obj_RequestClose(o);
        break;
    case 3:
        o->f1a4 = 4;
        o->f194--;
        if (o->f194 > 0) break;
        Obj_SetMessageWindowTextVisible(o, 0);
        switch (o->f35c) {
        case 0:
        case 2:
            if (o->f10 + o->f14 <= 0) break;
            o->f10 -= 0x18;
            if (o->f10 + o->f14 > 0) break;
            o->f10 = -o->f14;
            o->f1a4 = 5;
            return 1;
        case 1:
        case 3:
            if (o->f10 >= 0x100) break;
            o->f10 += 0x18;
            if (o->f10 < 0x100) break;
            o->f10 = 0x100;
            o->f1a4 = 5;
            return 1;
        }
        break;
    }
    return 0;
}
