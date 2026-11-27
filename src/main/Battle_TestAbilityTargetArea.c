#include "types.h"
typedef struct { u8 x, y; } Pt;
typedef struct { u32 b0 : 1; u32 b1 : 1; } F20;
typedef struct { u32 pad : 17; u32 b17 : 1; } B17;
typedef struct { u8 pad[0xb]; u8 b0b; u8 pad2[3]; u8 b0f; u8 b10; u8 pad3[0xf]; F20 f20; } Rec;
typedef struct { u8 pad[0xc90c]; struct { u8 pad[0xc]; void (*f)(s32); } *p; } Hd;
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32);
extern s32 Ability_UsesContiguousTargetDisplacement(s32);
extern void ScriptVm_ClearGlobals(s32, s32);
extern Rec *AbilityData_GetRecord(s32);
extern s32 Battle_BuildAbilityTileList(Pt *, s32, u16, u16, s32, u8, u8, s8, s8);
extern s32 Ability_UsesTargetModeEighteen(s32);
extern Pt *Mem_AllocHeap5(s32);
extern s32 UnitActorManager_FindActorCoveringTile(s32, s32, s32);
extern void *BattleMapObject_FindFirstEntryAtTile(s32, s32, s32);
extern u32 *BattleMapObject_GetTileData(void *);
extern s32 Unit_GetProperty(s32, s32);
extern u32 BattleMapObject_IsTileAuxPlaybackAllowed(u32 *);
extern s32 Dir_FromDelta(s32, s32);
extern s32 Unit_IsAdjacentTypeRange5CTo61TargetAllowed(s32, s32);
extern s32 UnitActor_GetUnit(s32);
extern s32 Battle_GetAbilityTargetResultClass(s32, s32, s32, s32);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32, s32, s32);
extern s32 Ability_PrefersDirectionTargetSelection(s32);
extern s32 Ability_SkipsTargetTileOccupantRequirement(s32);
extern s32 UnitList_CollectUnitsWithUnsetTilePosition(u32 *, s32);
extern s32 Ability_HasEffectType2A(s32);
extern s32 Battle_SelectUnitsForFreeTiles(u32 *, s32, Pt *, s32);
extern void Mem_Free(void *);
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_TestAbilityTargetArea(s32 a, s32 b, u16 c, u16 d, u8 e, u8 f, u8 g, u8 h, s32 i, s32 j, s32 k, u32 *out)
{
    u32 tabB[12];
    u32 tabA[12];
    s32 n;
    s32 s38;
    s32 s34;
    s32 s30;
    s32 s2c;
    s32 mode;
    u32 s24;
    Rec *rec;
    Pt *buf;
    s32 ent;
    s32 idx;
    s32 r7;
    s32 r11;
    s32 cnt;
    s8 sh;
    s8 sg;
    mode = MapCursor_GetMode();
    if (Ability_UsesContiguousTargetDisplacement(d) != 0) return 1;
    *(volatile u32 *)out = 0;
    ScriptVm_ClearGlobals(*(s32 *)(a + 0xc000u + 0x4a4), 0x10);
    rec = AbilityData_GetRecord(d);
    sh = (s8)h;
    sg = (s8)g;
    idx = i;
    n = Battle_BuildAbilityTileList(0, b, c, d, idx, e, f, sg, sh);
    if (n == 0) return 0;
    if (Ability_UsesTargetModeEighteen(d) != 0) return 1;
    buf = Mem_AllocHeap5(n * 2u);
    Battle_BuildAbilityTileList(buf, b, c, d, idx, e, f, sg, sh);
    s34 = 0;
    s38 = 0;
    s30 = 0;
    s2c = 0;
    r11 = 0;
    if (mode == 1 || mode == 4) MapCursor_SetMode(4);
    else MapCursor_SetMode(s34);
    idx = 0;
    s24 = idx;
    goto lc;
lb:
    {
        ent = UnitActorManager_FindActorCoveringTile(a + 0x9db8, buf[idx].x, buf[idx].y);
        {
            void *p = BattleMapObject_FindFirstEntryAtTile(a + 0xc728, buf[idx].x, buf[idx].y);
            if (p != 0) {
                u32 *q = BattleMapObject_GetTileData(p);
                BOOL bb = (Unit_GetProperty(b, 8) & 1) != 0;
                if (!bb) r11 |= BattleMapObject_IsTileAuxPlaybackAllowed(q);
                else r11 |= ((B17 *)q)->b17;
            }
        }
        if (g == buf[idx].x && h == buf[idx].y) {
            s30 = 1;
            if (ent == 0) *out = 1;
        }
        r7 = 0;
        if (k != 0) {
            if (Unit_IsAdjacentTypeRange5CTo61TargetAllowed(b, Dir_FromDelta((s8)(buf[idx].x - (u32)e), (s8)(buf[idx].y - (u32)f))) != 0) r7 = 1;
        } else if (i == 1 || (g == buf[idx].x && h == buf[idx].y)) {
            s32 t;
            if (ent == 0) t = 0;
            else t = UnitActor_GetUnit(ent);
            r7 = Battle_GetAbilityTargetResultClass(a, d, b, t);
            s24 = (u8)(s24 + 1);
            if (s24 >= 8) {
                (*((Hd *)a)->p->f)(1);
                s24 = 0;
            }
        }
        if (r7 != 0) {
            s38 = 1;
            if (g == buf[idx].x && h == buf[idx].y) {
                if (ent != 0) s34 = 1;
            }
            if (e == buf[idx].x && f == buf[idx].y) {
                if (ent != 0) s2c = 1;
            }
        }
    }
    idx++;
lc:
    if (idx < n) goto lb;
    if (s2c != 0 && rec->f20.b1 == 0) {
        if (d != 0x31f) { r7 = 0; goto end; }
        if (Battle_HasWeaponAttackAreaExpansion(b, d, c) == 0) { r7 = 0; goto end; }
    }
    if (j == 0) {
        if (s30 == 0) {
            if (Ability_PrefersDirectionTargetSelection(d) == 0) r7 = 0;
            else r7 = s38;
            goto end;
        }
        if (rec->b10 == 2) { r7 = 1; goto end; }
        if (Ability_SkipsTargetTileOccupantRequirement(d) != 0 || Battle_HasWeaponAttackAreaExpansion(b, d, c) != 0) {
            if (rec->b10 != 8) { r7 = 1; goto end; }
        }
        r7 = (s34 != 0);
        if (rec->b10 == 8 && r7 == 0) {
            if (rec->b0f == 1) {
                if (UnitList_CollectUnitsWithUnsetTilePosition(tabB, 0xc) == 0) goto end;
                r7 = (*out != 0);
            } else {
                r7 = (*out != 0);
            }
        }
        goto end;
    }
    if (Ability_HasEffectType2A(d) != 0 && s38 == 0) {
        cnt = UnitList_CollectUnitsWithUnsetTilePosition(tabA, 0xc);
        if (rec->b0b != 5) cnt = Battle_SelectUnitsForFreeTiles(tabA, cnt, buf, n);
        if (cnt != 0) {
            r7 = 0;
            idx = r7;
            goto c2;
        b2:
            r7 = Battle_GetAbilityTargetResultClass(a, d, b, tabA[idx]);
            if (r7 != 0) goto end;
            idx++;
        c2:
            if (idx < cnt) goto b2;
            idx = 0;
            goto end;
        }
    }
    if (rec->b10 == 2) {
        r7 = (r11 != 0);
    } else if (rec->b10 == 8) {
        r7 = (s38 != 0);
    } else if (Ability_SkipsTargetTileOccupantRequirement(d) != 0 || Battle_HasWeaponAttackAreaExpansion(b, d, c) != 0) {
        r7 = (s38 != 0);
    } else {
        r7 = (s34 != 0);
    }
end:
    MapCursor_SetMode(mode);
    Mem_Free(buf);
    return r7 != 0;
}
