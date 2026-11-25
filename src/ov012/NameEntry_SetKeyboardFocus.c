#include "types.h"

typedef struct { u8 pad[0x87]; u8 f87; u8 f88; u8 pad2[3]; s32 f8c; s32 f90; s32 f94; s32 f98; u32 f9c; } O;

extern void func_020b3be0(u32, s32, s32, s32);

void NameEntry_SetKeyboardFocus(O *o, s32 a, s32 b) {
    if (a == -1 || b == -1) {
        o->f8c = -1;
        o->f90 = -1;
        o->f94 = -1;
        return;
    }
    if (a < -1) return;
    if (a >= o->f87) return;
    if (b < -1) return;
    if (b >= o->f88) return;
    o->f8c = a;
    o->f90 = b;
    o->f94 = a * o->f88 + b;
    func_020b3be0(o->f9c, 0, o->f94, 0);
}
