#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 w8;
} Obj;

extern s32 data_ov011_02143df8;
extern void func_ov011_02143984(void);
extern Obj *func_0201db30(s32, void *, s32, s32);

void func_ov011_02143ae0(s32 arg) {
    Obj *o;
    data_ov011_02143df8 = 0;
    o = func_0201db30(arg, func_ov011_02143984, 0x1000, 0xa8);
    o->w8 = arg;
}
