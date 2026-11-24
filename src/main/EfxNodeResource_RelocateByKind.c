#include "types.h"

extern void EfxNodeResource_RelocateCommonTables(void *, s32);
extern void func_020300a8(void *, s32);
extern void func_0202bf98(void *, s32);
extern void func_02030104(void *, s32);
extern void func_0202c0ac(void *, s32);
extern void func_0202bfec(void *, s32);
extern void func_0202c04c(void *, s32);
extern void func_020300bc(void *, s32);
extern void func_02030020(void *, s32);

void EfxNodeResource_RelocateByKind(u8 *nodeResource, s32 relocationDelta)
{
    switch (nodeResource[0x222]) {
    case 0: EfxNodeResource_RelocateCommonTables(nodeResource, relocationDelta); break;
    case 1: func_020300a8(nodeResource, relocationDelta); break;
    case 2: func_0202bf98(nodeResource, relocationDelta); break;
    case 3: func_02030104(nodeResource, relocationDelta); break;
    case 4: func_0202c0ac(nodeResource, relocationDelta); break;
    case 5: func_0202bfec(nodeResource, relocationDelta); break;
    case 6: func_0202c04c(nodeResource, relocationDelta); break;
    case 7: func_020300bc(nodeResource, relocationDelta); break;
    case 8: func_02030020(nodeResource, relocationDelta); break;
    }
}
