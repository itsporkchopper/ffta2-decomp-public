#include "types.h"
typedef struct { u8 pad[0x2c]; u32 f; } O;
extern void UnitActorManager_SetAnimationLooping(u32, O *, u32);
extern void UnitActorManager_SetAnimationPaused(u32, O *, u32);
extern void UnitActor_ForceLayerPalettes(O *, u32);
extern void func_0205934c(u32, O *, u32);
extern void func_02059428(u32, O *, u32);
extern u32 UnitActor_ArePaletteUpdatesEnabled(O *);
extern void func_0205ef90(O *);
extern void UnitActor_RebuildPaletteBuffer(u32, O *);
void UnitActor_ApplyAnimationControlFlags(u32 a, O *o, u32 m)
{
    UnitActorManager_SetAnimationLooping(a, o, (m & 4) != 0);
    UnitActorManager_SetAnimationPaused(a, o, (m & 2) != 0);
    UnitActor_ForceLayerPalettes(o, (m & 0x40) != 0);
    func_0205934c(a, o, (m & 0x400) != 0);
    func_02059428(a, o, (m & 0x200) != 0);
    if (m & 0x800) {
        if (UnitActor_ArePaletteUpdatesEnabled(o) != 0) {
            func_0205ef90(o);
            UnitActor_RebuildPaletteBuffer(a, o);
        }
    }
    o->f &= ~0xe00000;
    if (m & 8) o->f |= 0x200000;
    if (m & 0x10) o->f |= 0x400000;
    if (m & 0x20) o->f |= 0x800000;
}
