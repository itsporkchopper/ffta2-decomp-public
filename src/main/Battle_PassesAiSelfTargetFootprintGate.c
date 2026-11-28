#include "types.h"
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; } P;
typedef struct { u8 pad[4]; u8 f4; u8 f5; } A;
typedef struct { u8 pad[0xc0]; P *fc0; } B;
extern u32 UnitActor_GetUnit(B *b);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 Array_ContainsBytePair(u32 c, u32 d, u32 e, u32 f);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(B *b, u32 j, u32 i, u16 n);
s32 Battle_PassesAiSelfTargetFootprintGate(A *a, B *b, u32 c, u32 d)
{
    u32 v = Unit_GetBattleSlotProperty(UnitActor_GetUnit(b), 0x34);
    u8 j;
    u8 i;
    if (b->fc0 == 0) {
        return Array_ContainsBytePair(c, d, a->f4, a->f5) != 0 ? 1 : 0;
    }
    i = 0;
    goto oc;
ob:
    j = 0;
    goto ic;
ib:
    if (Array_ContainsBytePair(c, d, j, i) == 0) {
        if (Battle_IsActorTileAllowedBySearchAndObjects(b, j, i, v) != 0) return 1;
    }
    j++;
ic:
    if (j < b->fc0->f10) goto ib;
    i++;
oc:
    if (i < b->fc0->f11) goto ob;
    return 0;
}
