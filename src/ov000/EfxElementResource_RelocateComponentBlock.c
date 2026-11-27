#include "types.h"

typedef struct {
    u8 pad0[0x91];
    u8 f91;
    u16 lo:4;
    u16 f92:2;
} O;
extern void Curve_RelocateVectorTables(void *, s32);
extern void Curve_RelocateColorTables(void *, s32);
extern void Curve_RelocateChannelTables(void *, s32);
extern void Curve_RelocateLinearChannelTables(void *, s32);
extern void EfxElementResource_ResolveComponentReferences(void *);

u8 *EfxElementResource_RelocateComponentBlock(u8 *self, s32 a) {
    Curve_RelocateVectorTables(self, a);
    Curve_RelocateColorTables(self + 0x34, a);
    Curve_RelocateChannelTables(self + 0x78, a);
    Curve_RelocateLinearChannelTables(self + 0xc8, a);
    if (((O *)self)->f92 == 0) {
        ((O *)self)->f91 = 0;
    }
    EfxElementResource_ResolveComponentReferences(self);
    return self + 0xd8;
}
