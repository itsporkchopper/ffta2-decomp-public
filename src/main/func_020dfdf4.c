#include "types.h"

typedef struct { u8 pad[0x24]; u8 sub[0x5a]; u8 f7e; } O;
extern struct { s32 pad[10]; O *o; } data_02131644;
extern s32 UiElement_FindById(void *p, s32 n);
extern void func_020b0c0c(s32 a, s32 b, s32 c, s32 d, s32 e);

void func_020dfdf4(u8 v)
{
    s32 h;

    if (data_02131644.o == 0) return;
    data_02131644.o->f7e = v;
    h = UiElement_FindById(data_02131644.o->pad + 0x24, 2);
    func_020b0c0c(h, 3, 1, 0, data_02131644.o->f7e);
}
