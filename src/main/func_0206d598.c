#include "types.h"
typedef struct { u8 pad[0xc918]; s32 f918; } G;
extern G *func_020672ec(void);
extern void func_02061370(s32);
void func_0206d598(s32 a)
{
    if (func_020672ec() != 0) func_020672ec()->f918 = 0;
    func_02061370(a);
    if (func_020672ec() == 0) return;
    func_020672ec()->f918 = a;
}
