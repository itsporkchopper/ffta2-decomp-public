#include "types.h"

typedef struct {
    u8 pad[0x8c];
    s32 f8c_0 : 1;
    s32 f8c_1 : 1;
    u8 pad2[0x1e4 - 0x90];
    void *a;
    u32 pad3[2];
    void *b;
    void *c;
} O;

extern s32 func_ov012_02135c98(void *);
extern s32 func_ov012_02135ca8(void *);
extern void func_ov012_02135554(void *, u32, u32);

void func_ov012_021364c0(O *o)
{
    if (func_ov012_02135c98(o->c) == 0) o->f8c_0 = 0; else o->f8c_0 = 1;
    func_ov012_02135554(o->b, 0, !o->f8c_0);
    if (func_ov012_02135ca8(o->c) != 0) o->f8c_1 = 1; else o->f8c_1 = 0;
    func_ov012_02135554(o->b, 1, !o->f8c_1);
}
