#include "types.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 pad1[0x1c];
    s32 f3c;
    s32 f40;
    s32 f44;
} G;

extern struct { u8 pad[4]; u16 f4; } gItemInfoState;
extern struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 pad1[0x1c];
    s32 f3c;
    s32 f40;
    s32 f44;
} gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad;
extern const u8 gJobLabelIdsByAtlasIndexStorage[];
extern u16 *ItemData_GetRecord(u32);
extern u8 *JobLabel_GetUnitTypes(u32);
extern u8 *SystemData_GetUnitTypeRequirementRecord(u32);
extern u32 UnitData_GetProperty(s32, u32, u32);
extern s32 UnitRoster_FindByProperty(s32, u32);
extern s32 SaveData_GetFlag(u32);
extern u8 *Mem_AllocByCategory(s32, s32);
extern void MI_CpuCopy8(s32, void *, s32);
extern void TransferQueue_PushAndFree(s32, s32, void *, s32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps(void)
{
    u8 *B;
    u8 *pp[2];
    u32 i;
    u8 *arr2;
    u32 t;
    u32 id, ch;
    u32 w;
    s32 m;
    u16 hd;
    u8 *q;
    u32 q0, q4;
    s32 sel;
    u32 o0, o1;
    s32 ok;
    u32 v;
    u32 j;

    hd = *ItemData_GetRecord(gItemInfoState.f4);
    pp[0] = Mem_AllocByCategory(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f14, 0);
    MI_CpuCopy8(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f18, pp[0], gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f14);
    B = Mem_AllocByCategory(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f3c, 0);
    pp[1] = B;
    MI_CpuCopy8(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f40, B, gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f3c);
    i = 0;
    goto cond;
body:
    {
        ch = *JobLabel_GetUnitTypes(t);
        w = UnitData_GetProperty(0, ch, 0x87) & 0xff;
        q = SystemData_GetUnitTypeRequirementRecord(w);
        q0 = *(u16 *)q;
        q = SystemData_GetUnitTypeRequirementRecord(w);
        q4 = q[4];
        if (((s32)i >> 2) & 1) {
            m = ((s32)i >> 3) * 0xc0;
            o0 = m + (((u32)i << 29) >> 25) + 0x40;
            sel = 1;
        } else {
            m = ((s32)i >> 3) * 0xc0;
            o0 = m + (((u32)i << 29) >> 25);
            sel = 0;
        }
        o1 = o0 + 0x40;
        if (ch == 0x91) {
            ok = UnitRoster_FindByProperty(4, 7) != 0;
        } else {
            if (q0 != 0) {
                if (SaveData_GetFlag(q0) == 0) goto zero;
            }
            if (q4 != 0) {
                if (UnitRoster_FindByProperty(4, q4) == 0) goto zero;
            }
            ok = 1;
            goto done;
zero:
            ok = 0;
done:;
        }
        if (ok != 0) {
            v = UnitData_GetProperty(0, ch, hd + 0x8f);
            if (gItemInfoState.f4 == 0) v = 0;
            j = 0;
            goto c1;
b1:
            {
                u32 index0, index1;
                u16 cell;
                index0 = o0 + j * 2;
                cell = *(u16 *)&pp[sel][index0];
                index1 = o1 + j * 2;
                j++;
                *(u16 *)&pp[sel][index0] = (cell & 0xfff) | ((3 - v) << 12);
                *(u16 *)&pp[sel][index1] = (*(u16 *)&pp[sel][index1] & 0xfff) | ((3 - v) << 12);
            }
c1:
            if ((s32)j < 8) goto b1;
        } else {
            arr2 = pp[sel];
            j = 0;
            goto c2;
b2:
            *(u16 *)&arr2[o0 + j * 2] = (0x3c0 + j + sel * 8) | 0x3000;
            *(u16 *)&arr2[o1 + j * 2] = (0x3e0 + j + sel * 8) | 0x3000;
            j++;
c2:
            if ((s32)j < 8) goto b2;
        }
    }
    i++;
cond:
    t = gJobLabelIdsByAtlasIndexStorage[i];
    if (t != 0) goto body;
    TransferQueue_PushAndFree(0x18, gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f1c, pp[0], gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f14);
    TransferQueue_PushAndFree(0x1a, gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f44, B, gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.f3c);
}
