#include "types.h"

extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } data_02127cfc;
extern void func_02022520(u32);
extern void Mem_FreeAny(u32);

void func_02021ffc(void)
{
    if (data_02127cfc.pc != 0) {
        func_02022520(data_02127cfc.pc);
        Mem_FreeAny(data_02127cfc.pc);
        data_02127cfc.pc = 0;
    }
    if (data_02127cfc.p4 == 0) return;
    func_02022520(data_02127cfc.p4);
    Mem_FreeAny(data_02127cfc.p4);
    data_02127cfc.p4 = 0;
}
