#include "types.h"

extern void EfxNodeResource_RelocateCommonTables(void *, s32);
extern void EfxNodeResource_RelocateKind1Tables(void *, s32);
extern void EfxNodeResource_RelocateKind2Tables(void *, s32);
extern void EfxNodeResource_RelocateKind3Tables(void *, s32);
extern void EfxNodeResource_RelocateKind4Tables(void *, s32);
extern void EfxNodeResource_RelocateKind5Tables(void *, s32);
extern void EfxNodeResource_RelocateKind6Tables(void *, s32);
extern void EfxNodeResource_RelocateKind7Tables(void *, s32);
extern void EfxNodeResource_RelocateKind8Tables(void *, s32);

void EfxNodeResource_RelocateByKind(u8 *nodeResource, s32 relocationDelta)
{
    switch (nodeResource[0x222]) {
    case 0: EfxNodeResource_RelocateCommonTables(nodeResource, relocationDelta); break;
    case 1: EfxNodeResource_RelocateKind1Tables(nodeResource, relocationDelta); break;
    case 2: EfxNodeResource_RelocateKind2Tables(nodeResource, relocationDelta); break;
    case 3: EfxNodeResource_RelocateKind3Tables(nodeResource, relocationDelta); break;
    case 4: EfxNodeResource_RelocateKind4Tables(nodeResource, relocationDelta); break;
    case 5: EfxNodeResource_RelocateKind5Tables(nodeResource, relocationDelta); break;
    case 6: EfxNodeResource_RelocateKind6Tables(nodeResource, relocationDelta); break;
    case 7: EfxNodeResource_RelocateKind7Tables(nodeResource, relocationDelta); break;
    case 8: EfxNodeResource_RelocateKind8Tables(nodeResource, relocationDelta); break;
    }
}
