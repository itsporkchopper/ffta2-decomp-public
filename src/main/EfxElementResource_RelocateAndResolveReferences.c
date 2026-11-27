#include "types.h"

extern void *EfxElementResource_RelocateBaseChannels(void *p, s32 a);
extern void Curve_RelocateColorTables(void *p, s32 a);
extern void Curve_RelocateVectorTables(void *p, s32 a);
extern void Curve_RelocateChannelTables(void *p, s32 a);
extern void Curve_RelocateLinearChannelTables(void *p, s32 a);
extern void EfxElementResource_RelocateComponentBlock(void *p, s32 a);
extern void *Efx_FindResourceNodeByKeyParts(s32 a, s32 b, s32 c);

typedef struct { u8 b[0xd8]; } ED8;
typedef struct {
    u8 pad[0x150];
    ED8 componentBlocks[4];
    u8 q[0x30];
    void *resolvedReferences[0x20];
} P;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void *EfxElementResource_RelocateAndResolveReferences(P *elementResource, s32 relocationDelta)
{
    u8 *referenceSelectors;
    s32 i;
    EfxElementResource_RelocateBaseChannels(elementResource, relocationDelta);
    Curve_RelocateColorTables((u8 *)elementResource + 0x50, relocationDelta);
    Curve_RelocateVectorTables((u8 *)elementResource + 0x94, relocationDelta);
    Curve_RelocateVectorTables((u8 *)elementResource + 0xc8, relocationDelta);
    Curve_RelocateVectorTables((u8 *)elementResource + 0xfc, relocationDelta);
    Curve_RelocateChannelTables((u8 *)elementResource + 0x130, relocationDelta);
    Curve_RelocateLinearChannelTables((u8 *)elementResource + 0x140, relocationDelta);
    i = 0;
    goto c1;
b1:
    EfxElementResource_RelocateComponentBlock(&elementResource->componentBlocks[i], relocationDelta);
    i++;
c1:
    if (i < 4) goto b1;
    referenceSelectors = elementResource->q;
    i = 0;
    goto c2;
b2:
    if (referenceSelectors[i] != 0) {
        elementResource->resolvedReferences[i] = Efx_FindResourceNodeByKeyParts(0, 0x54, referenceSelectors[i]);
    } else {
        elementResource->resolvedReferences[i] = 0;
    }
    i++;
c2:
    if (i < 0x20) goto b2;
    return (u8 *)elementResource + 0x560;
}
