#include "types.h"
typedef struct { u8 pad[0xc0]; void *f0c0; } H;
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinMoveUnitAlongTileSearchPathArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern H *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 ScriptBuiltin_EnsureUnitTileSearchRequest(void *, u32);
extern s32 Battle_IsTileSearchRequestQueued(void *p);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Battle_BuildTileSearchPath(void *h, void *buf, s32 a, s32 b);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern void UnitActor_AnnotateMovementPath(H *h, void *buf, s32 a, s32 b, s32 c);
extern void UnitActor_RunMovementWithCameraTracking(u8 *a, H *h, void *buf, s32 d, void *v);
s32 ScriptBuiltin_MoveUnitAlongTileSearchPath(void *self, u32 functionId)
{
    s32 a, b, c, d;
    u8 buf[0x100];
    H *h;
    s32 t;
    u8 *g;
    ScriptVm_ReadArguments(self, gScriptBuiltinMoveUnitAlongTileSearchPathArgumentFormat, &a, &b, &c, &d);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h != 0) {
        if (h->f0c0 == 0) {
            ScriptBuiltin_EnsureUnitTileSearchRequest(self, 0x108);
            t = 1;
        w:
            if (Battle_IsTileSearchRequestQueued(h->f0c0) != 0) {
                ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
                goto w;
            }
        }
        MI_CpuFill8(buf, 0, 0x100);
        Battle_BuildTileSearchPath(h->f0c0, buf, (u8)b, (u8)c);
        t = Unit_GetBattleSlotProperty(a, 0x2e);
        UnitActor_AnnotateMovementPath(h, buf, (u8)t, (u8)Unit_GetBattleSlotProperty(a, 0x2f), 0);
        g = Battle_GetContext();
        UnitActor_RunMovementWithCameraTracking(g + 0x1b8 + 0x9c00, h, buf, d, *(void **)(Battle_GetContext() + 0xc000 + 0x90c));
    }
    return 2;
}
