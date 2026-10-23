#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0x2a]; s32 f38; } O;
extern s32 func_020a2d50(u32);
extern void func_020a18a4(s32, s32 *);
extern void func_020a4be0(s32);
void func_020a2e68(O *o, u32 k) {
    s32 r = func_020a2d50(k);
    if (o->f38 == -1) {
        return;
    }
    if ((o->fc & 0x100) == 0) {
        func_020a18a4(r, &o->f38);
    } else {
        func_020a4be0(o->f38);
    }
    o->f38 = -1;
}
