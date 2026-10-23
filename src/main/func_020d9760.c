#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern const char data_0211ddd4[];
typedef struct { u8 pad[0xda]; u16 hda; } O;
extern O *func_0205d828(void *, s32);
s32 func_020d9760(void *s)
{
    s32 a, b;
    O *o;
    func_01ff9218(s, data_0211ddd4, &a, &b);
    o = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (o != 0) {
        if (b != 0) o->hda |= 0x40; else o->hda &= ~0x40;
    }
    return 2;
}
