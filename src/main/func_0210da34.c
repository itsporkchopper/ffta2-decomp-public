#include "types.h"

typedef struct { u8 pad[8]; u32 f8; } G;
extern G data_021325e4;
extern void Mem_Free(u32 a);
extern void func_02006ba0(u32 a);

void func_0210da34(u16 *p)
{
    if (data_021325e4.f8 != 0) {
        Mem_Free(data_021325e4.f8);
        data_021325e4.f8 = 0;
    }
    func_02006ba0(*p);
    *p = 0;
}
