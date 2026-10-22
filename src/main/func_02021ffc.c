#include "types.h"

extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } data_02127cfc;
extern void func_02022520(u32);
extern void func_02030454(u32);

void func_02021ffc(void)
{
    if (data_02127cfc.pc != 0) {
        func_02022520(data_02127cfc.pc);
        func_02030454(data_02127cfc.pc);
        data_02127cfc.pc = 0;
    }
    if (data_02127cfc.p4 == 0) return;
    func_02022520(data_02127cfc.p4);
    func_02030454(data_02127cfc.p4);
    data_02127cfc.p4 = 0;
}
