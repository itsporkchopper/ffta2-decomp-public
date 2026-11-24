#include "types.h"

extern void *UnitActor_GetUnit(void *o);
extern u32 func_02065ea8(void *a);
extern u32 func_02065ec4(void *a);
extern void func_020487c4(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_020486b0(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_02048978(u32 a, u32 b, u32 c, u32 d);
extern void func_0205eca8(void *o);

typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u8 pad2[0xe4 - 0xda];
    u32 e4;
    u32 e8;
    u16 ec;
} O;

void func_0205e1b4(O *o, u32 x)
{
    u32 t = (u16)((s32)o->ec >> 1);
    if (t == 0) return;
    if (func_02065ea8(UnitActor_GetUnit(o)) != 0 || func_02065ec4(UnitActor_GetUnit(o)) != 0) {
        func_020487c4(o->e4, o->e8, x, 0x1f, t);
    } else if (o->d8 != 1) {
        func_020486b0(o->e4, o->e8, x, 0x1f, t);
    } else {
        u32 a;
        func_02048978(o->e4, o->e8, 0x1f, t);
        a = o->e4;
        func_020486b0(a, a, x, 0x1f, t);
    }
    func_0205eca8(o);
}
