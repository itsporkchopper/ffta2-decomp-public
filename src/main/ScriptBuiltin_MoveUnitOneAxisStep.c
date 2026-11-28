#include "types.h"
extern u8 *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
extern void Dir_DecodeAxisStep(u32, s8 *, s8 *);
extern void UnitActor_GetBattleSlotPosition(u8 *, u8 *, u8 *);
extern void UnitActor_AnnotateMovementPath(u8 *, u8 *, u8, u8, u32);
extern void UnitActor_RunMovementWithCameraTracking(u8 *, u8 *, u8 *, u32, u32);
extern void UnitActor_SyncTilePlacementFromWorldPosition(u8 *);
extern const u8 gScriptBuiltinMoveUnitOneAxisStepArgumentFormat[];
s32 ScriptBuiltin_MoveUnitOneAxisStep(void *vmContext, u32 functionId)
{
    u8 *self = vmContext;
    struct { u8 s4, s5; s8 s6, s7; struct { u8 b0, b1; s8 b2, b3; u8 b4, b5; u8 b6, b7; } buf; u32 s10, s14, s18; } L;
    u8 *h;
    u32 x, y, z;
    ScriptVm_ReadArguments(self, gScriptBuiltinMoveUnitOneAxisStepArgumentFormat, &L.s18, &L.s14, &L.s10);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, L.s18);
    *(u32 *)(self + 0x208) = 0;
    if (h != 0) {
        Dir_DecodeAxisStep(L.s14, &L.s7, &L.s6);
        UnitActor_GetBattleSlotPosition(h, &L.s5, &L.s4);
        z = 0;
        L.buf.b1 = z;
        x = L.s5 + L.s7;
        y = L.s4 + L.s6;
        L.buf.b6 = (u8)x;
        L.buf.b6 = (u8)x;
        L.buf.b3 = y;
        L.buf.b7 = (u8)y;
        L.buf.b7 = (u8)y;
        L.buf.b2 = x;
        L.buf.b5 = 0xff;
        UnitActor_AnnotateMovementPath(h, (u8 *)&L.buf, L.s5, L.s4, z);
        {
            u8 *a = Battle_GetContext();
            u8 *b = Battle_GetContext();
            UnitActor_RunMovementWithCameraTracking(a + 0x9db8, h, (u8 *)&L.buf, L.s10, *(u32 *)(b + 0xc90c));
        }
        *(u32 *)(self + 0x208) = 1;
        UnitActor_SyncTilePlacementFromWorldPosition(h);
    }
    return 2;
}
