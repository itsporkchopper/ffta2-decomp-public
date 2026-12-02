#include "obj_window.h"

typedef struct E { u16 cnt : 10; u16 mid : 5; u16 on : 1; u16 pad; } E;
typedef struct P {
    u8 pad0[0x1c];
    s32 f1c;
} P;
typedef struct P2 { u8 pad0[0x148]; u32 pad_b : 3; u32 b3 : 1; } P2;
extern P *TextObject_FindById(s32 id);

#pragma opt_strength_reduction off
#pragma opt_propagation off
void Obj_FastForwardFramedWindowText(ObjFramedWindow *window)
{
    u32 i = 0;
    goto cond;
body:
    if (window->primaryLineTextObjectIds[i] != -1) {
        P *textObject = TextObject_FindById(window->primaryLineTextObjectIds[i]);
        if (textObject != 0) {
            s32 j;
            if (textObject->f1c != 0) textObject->f1c = 0;
            j = 0;
            goto jc;
        jb:
            {
                E *e = (E *)((u8 *)textObject + 0x26 + j * 4);
                j++;
                if (e->cnt > 1) e->cnt = 1;
            }
        jc:
            if (((E *)((u8 *)textObject + 0x26 + j * 4))->on == 1) goto jb;
            ((P2 *)textObject)->b3 = 0;
        }
    }
    i++;
cond:
    if (i < 10) goto body;
}
