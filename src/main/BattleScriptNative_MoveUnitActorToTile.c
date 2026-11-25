#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u8 pad[0x30]; s16 f30; u8 pad2[2]; s16 f34; } H;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c5dc[];
extern H *UnitActor_FindByUnit(s32, s32);
extern s32 VEC_Distance(V *, V *);
extern s32 _s32_div_f(s32, s32);
extern void UnitActor_QueuePositionMove(s32, H *, s16, s16, s16, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, s32);
s32 BattleScriptNative_MoveUnitActorToTile(S *s)
{
    s32 a, b, c, d;
    V v1, v2;
    H *h;
    s32 r;
    ScriptVm_ReadArguments(s, data_0211c5dc, &a, &b, &c, &d);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h != 0) {
        v1.x = h->f30 << 12;
        v1.z = h->f34 << 12;
        v2.x = (b * 32 + 16) << 12;
        v2.z = (c * 32 + 16) << 12;
        v2.y = 0;
        v1.y = 0;
        r = VEC_Distance(&v1, &v2);
        r = _s32_div_f(r, d);
        UnitActor_QueuePositionMove(Battle_GetContext() + 0x1b8 + 0x9c00, h, b * 32 + 16, c * 32 + 16, (s16)(r >> 12), 1);
        for (;;) {
            if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) != 0) break;
            (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
        }
    }
    return 2;
}
