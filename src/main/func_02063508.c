#include "types.h"
typedef struct { u8 pad[0x14]; u32 lo : 15; u32 f : 1; } B;
extern B *func_020b4e18(u32 o, s32 k);
void func_02063508(u32 o)
{
    func_020b4e18(o, 1)->f = 0;
}
