#include "types.h"

extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } data_02127cfc;
extern void EfxAux_ClearResource(u32);
extern void Mem_FreeAny(u32);

void EfxCommon_ReleaseAuxiliaryResources(void)
{
    if (data_02127cfc.pc != 0) {
        EfxAux_ClearResource(data_02127cfc.pc);
        Mem_FreeAny(data_02127cfc.pc);
        data_02127cfc.pc = 0;
    }
    if (data_02127cfc.p4 == 0) return;
    EfxAux_ClearResource(data_02127cfc.p4);
    Mem_FreeAny(data_02127cfc.p4);
    data_02127cfc.p4 = 0;
}
