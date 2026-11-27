#include "types.h"

typedef struct P { struct P *self; u32 f4; u8 b8; u8 b9; u8 pad[0xa]; u32 f14; u8 pad2[0x30]; } P;
typedef struct { u32 pad : 17; u32 f17 : 1; u32 f18 : 1; } B;
extern P *BattleSlot_GetArray(void);
extern void *BattleSlot_GetProperty(void *, s32);
extern u8 *UnitRoster_GetArray(void);
extern u8 *Unit_GetAuxiliaryFullRecordPool(void);
extern u8 *Unit_GetCompactRecordPool(void);
extern u32 Unit_EncodeStorageReference(void *);
extern void BattleSlot_UpdateDerivedProperties(void *);
extern void Battle_InsertUnitPointer(void *);
extern u32 Unit_GetProperty(void *, s32);
extern s32 Unit_TestFlagSafe(void *, s32);
extern u8 *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *, void *);
extern void EventScript_SetUnitTilePositionAndSyncActor(void *, s32, s32);
extern void UnitActor_SetAlphaByUnit(void *, s32);
extern void UnitActor_SetAlphaFactorByUnit(void *, s32);
extern void UnitActor_LockAlphaFactorByUnit(void *);
extern B *BattleMapObject_GetActiveTileDataByIndex(s32);
extern void BattleMapObject_CreateForTileData(u8 *, void *);
extern void Map_ApplySavedTileHighBitState(void);

static inline BOOL t20(void *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }
static inline BOOL t80(void *o) { return (Unit_GetProperty(o, 8) & 0x80) != 0; }

#pragma opt_lifetimes off
void EventScript_RestoreBattleUnitsAndMapObjects(s32 i)
{
    P *p = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    {
        u8 *r9;
        u32 v;
        u32 fl;
        u32 bits;
        v = (u16)((u32)BattleSlot_GetProperty(p, 0x38) >> 16);
        if (v == 0) goto next;
        switch (v >> 8) {
        case 0:
            r9 = UnitRoster_GetArray() + ((v & 0xff) - 1) * 0x11c;
            break;
        case 1:
            r9 = Unit_GetAuxiliaryFullRecordPool() + ((v & 0xff) - 1) * 0x11c;
            break;
        case 4:
            r9 = Unit_GetCompactRecordPool() + ((v & 0xff) - 1) * 0x14;
            break;
        }
        *(void **)r9 = p;
        p->self = (P *)r9;
        p->f14 = (u16)p->f14;
        p->f14 |= Unit_EncodeStorageReference(r9);
        BattleSlot_UpdateDerivedProperties(p);
        Battle_InsertUnitPointer(r9);
        fl = 0;
        if (t20(r9)) {
            if (t80(r9)) {
                fl = 1;
            }
        }
        if (fl != 0) goto next;
        if (Unit_TestFlagSafe(r9, 1) != 0) goto next;
        UnitActor_GetOrCreateDefault(Battle_GetContext() + 0x1b8 + 0x9c00, r9);
        EventScript_SetUnitTilePositionAndSyncActor(r9, p->b8, p->b9);
        bits = (u32)BattleSlot_GetProperty(p, 0x3a);
        if (bits & 1) UnitActor_SetAlphaByUnit(r9, 0);
        if (bits & 2) UnitActor_SetAlphaFactorByUnit(r9, 0);
        if (bits & 4) UnitActor_LockAlphaFactorByUnit(r9);
    }
next:
    i++;
    p++;
cond:
    if (i < 0x12) goto body;
    i = 0;
    goto cond2;
body2:
    {
        B *b = BattleMapObject_GetActiveTileDataByIndex(i);
        if (b != 0) {
            b->f17 = b->f18;
            BattleMapObject_CreateForTileData(Battle_GetContext() + 0x328 + 0xc400, b);
        }
    }
    i++;
cond2:
    if (i < 0x18) goto body2;
    Map_ApplySavedTileHighBitState();
}
