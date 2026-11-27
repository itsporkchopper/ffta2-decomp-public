#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0xc90c]; T *f90c; } S;
typedef struct { u8 pad[0x10]; u8 f10, f11; u8 pad2[0x23]; u8 f35; u16 f36; u32 f38; } N;
typedef struct { u32 pad : 17; u32 fl : 1; u32 pad2 : 6; u32 hi : 8; } R;
extern N *Battle_GetActionResultList(void *);
extern N *Battle_GetNextActionResultNode(void *, N *);
extern void BattleVisual_PlayUnitListEffectsAndClearFootprintObjects(S *, N *, T *);
extern void BattleVisual_RunActionListUnitEffects(S *, N *, u32);
extern void BattleVisual_RunActionPresentation(S *, N *);
extern u32 BattleMapObject_FindFirstEntryAtTile(void *, u32, u32);
extern u32 BattleMapObject_UnlinkEntry(void *, u32);
extern void BattleMapObject_TryClearTileData(u32);
extern u32 Unit_GetProperty(u32, u32);
extern void BattleMapObject_CreateOrReplaceTileEntry(void *, u32, u32, u32, u32);
extern R *BattleMapObject_GetTileData(void);
extern void UnitActorManager_ClearTextureUploadOnReuseSuppression(void *);
static inline BOOL bit(u32 h)
{
    return (Unit_GetProperty(h, 8) & 1) != 0;
}
void BattleVisual_RunActionListPresentations(S *self, void *list)
{
    R *r;
    N *n = Battle_GetActionResultList(list);
    goto cond;
body:
    if (n->f35 == 2) goto A;
    if (n->f35 != 0xc) goto L2;
    BattleVisual_PlayUnitListEffectsAndClearFootprintObjects(self, n, self->f90c);
    goto tail;
A:
    BattleVisual_RunActionListUnitEffects(self, n, 0);
    goto tail;
L2:
    if (n->f35 == 0xa) {
        BattleMapObject_TryClearTileData(BattleMapObject_UnlinkEntry((u8 *)self + 0x328 + 0xc400, BattleMapObject_FindFirstEntryAtTile((u8 *)self + 0x328 + 0xc400, n->f10, n->f11)));
    } else if (n->f35 == 0xb) {
        u32 t = bit(n->f38);
        BattleMapObject_CreateOrReplaceTileEntry((u8 *)self + 0x328 + 0xc400, (u8)n->f36, n->f10, n->f11, t);
        r = BattleMapObject_GetTileData();
        r->fl = (bit(n->f38) == 0);
        r->hi = (n->f36 & 0xff00) >> 8;
    }
    BattleVisual_RunActionPresentation(self, n);
tail:
    UnitActorManager_ClearTextureUploadOnReuseSuppression((u8 *)self + 0x1b8 + 0x9c00);
    n = Battle_GetNextActionResultNode(list, n);
cond:
    if (n != 0) goto body;
}
