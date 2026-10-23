#include "types.h"

typedef struct O { u8 pad[0x9e]; u8 kind; } O;
extern void func_0202943c(O *o, u32 b);
extern void func_02028c04(O *o, u32 b);
extern void func_02029574(O *o, u32 b);
extern void func_020298c8(O *o, u32 b);

void func_020285f4(O *o, u32 b)
{
    switch (o->kind) {
    case 0:
        func_0202943c(o, b);
        break;
    case 1:
        func_02028c04(o, b);
        break;
    case 2:
        func_02029574(o, b);
        break;
    case 3:
        func_020298c8(o, b);
        break;
    }
}
