#include "types.h"
typedef struct { u8 pad[0xc]; u32 fc; u32 f10; u32 f14; u32 f18; } O;
extern void func_02009594(void *, u32, u32);
void func_0200beec(O *o) {
    func_02009594(o, 0, 0x5c);
    o->f10 = 0;
    o->fc = 0;
    o->f18 = 0;
    o->f14 = 0;
}
