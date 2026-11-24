#include "types.h"
typedef struct { u32 f0; } Obj;
typedef struct { u8 pad0[0x40]; u32 f40; Obj o44; u8 pad48[0x104 - 0x48]; Obj *f104; u32 f108; u8 pad10c[8]; u32 f114; } G;
extern G data_02120b20;
extern void func_02007414(Obj *, u32);
extern void OS_WakeupThreadDirect(Obj *);
void func_0200f2c8(u32 a) {
    u32 g = (u32)&data_02120b20;
    func_02007414((Obj *)(g + 0x44), *(u32 *)(g + 0x108));
    *(Obj **)(g + 0x104) = (Obj *)(g + 0x44);
    *(u32 *)(g + 0x40) = a;
    *(u32 *)(g + 0x114) |= 8;
    OS_WakeupThreadDirect((Obj *)(g + 0x44));
}
