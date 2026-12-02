#include "types.h"

#include "efx_element.h"
extern void Curve_RelocateVectorTables(void *, s32);
extern void Curve_RelocateColorTables(void *, s32);
extern void Curve_RelocateChannelTables(void *, s32);
extern void Curve_RelocateLinearChannelTables(void *, s32);
extern void EfxElementResource_ResolveComponentReferences(EfxElementComponentResource *);

u8 *EfxElementResource_RelocateComponentBlock(EfxElementComponentResource *self, s32 relocationDelta) {
    Curve_RelocateVectorTables(&self->textureCoordinates, relocationDelta);
    Curve_RelocateColorTables(&self->color, relocationDelta);
    Curve_RelocateChannelTables(&self->value, relocationDelta);
    Curve_RelocateLinearChannelTables(&self->unk_c8, relocationDelta);
    if (self->unk_92_4 == 0) {
        self->vertexColorMode = 0;
    }
    EfxElementResource_ResolveComponentReferences(self);
    return (u8 *)(self + 1);
}
