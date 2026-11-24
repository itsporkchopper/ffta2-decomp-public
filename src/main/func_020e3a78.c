#include "types.h"
extern void UiObj_RequestDestroy(void *);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *);
extern s32 MsgGroup_GetLoadState(u32);
extern s32 UiTexture_FindByName(u32);
extern s32 func_020a3f2c(u32);
extern s32 SystemData_PollLoads(void);
extern s32 Sound_FinishCommonBankLoads(u32);
extern s32 ItemIcon_PollLoads(void);
extern s32 func_020cba64(void);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern s32 SndPlayer_FinishArchiveLoad(u32);
extern u32 func_020a5278(void *, u32, s32);
extern void ItemIcon_UnloadSlot(s32);
extern void UiObj_CallHandler(u32, void *);
extern u8 data_0211b164[];
extern u8 data_0211e1ec[];
extern u32 data_021316b4[];

typedef struct { u32 a, b, c; } L;
typedef struct { u8 type; u8 state; u8 b2; u8 g0 : 1; u8 g1 : 1; u8 g2 : 6; u32 f4; u32 f8; u32 fc; } E;
typedef struct { s32 f0 : 1; u32 r : 31; } F;
typedef struct {
    u8 pad0[0x78]; u32 f78; u32 f7c; F f80; u8 b84; u8 b85; u8 pad1[2]; u32 f88; u32 f8c; u32 f90; E e[1];
} O;

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_propagation off
void func_020e3a78(O *o) {
    L loc = *(L *)data_0211b164;
    E *r5;
    E *e;
    E *q;
    s32 i;
    if (o->b84 == 1) {
        if (o->f80.f0 == 0) return;
        UiObj_RequestDestroy(o);
        if (o != 0) o->f78 |= 0x80;
        o->f80.f0 = 0;
        return;
    }
    if (o->f8c & 0x1000) {
        s32 t;
        if (Battle_GetContext() == 0) t = 1;
        else t = UnitActor_AreAllQueuesEmpty((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00);
        if (t != 0) {
            o->f90 |= 0x1000;
            o->f8c &= ~0x1000;
        }
    }
    r5 = o->e;
    i = 0;
    goto cond1;
body1:
    {
        e = r5 + i;
        switch (e->state) {
        case 1:
            switch (e->type) {
            case 3:
                if (MsgGroup_GetLoadState(e->f4) == 2) e->state = 0;
                break;
            case 0: case 1:
                e->state = 0;
                break;
            case 2:
                if (UiTexture_FindByName(e->f4) == 0) {
                    e->state = 4;
                } else if (func_020a3f2c(e->f8) != 0) {
                    e->state = 0;
                }
                break;
            case 4:
                if (SystemData_PollLoads() != 0) e->state = 0;
                break;
            case 5:
                e->state = 0;
                break;
            case 6:
                if ((data_021316b4[0] & (1 << (u16)e->f4)) == 0) e->state = 0;
                break;
            case 9:
                if (Sound_FinishCommonBankLoads(e->f4) != 0) e->state = 0;
                break;
            case 10:
                if (ItemIcon_PollLoads() != 0) e->state = 0;
                break;
            case 13:
                if (func_020cba64() != 0) e->state = 0;
                break;
            default:
                break;
            }
            break;
        case 2:
            switch (e->type) {
            case 3:
                if (MsgGroup_GetLoadState(e->f4) == 2) e->state = 3;
                break;
            case 4:
                if (SystemData_PollLoads() != 0) e->state = 3;
                break;
            case 5:
                if (UiResource_AreLoadsComplete() != 0) e->state = 3;
                break;
            case 6:
                if (FileEntry_IsDone(e->fc) != 0) {
                    u32 idx = (u16)e->f4;
                    FileEntry_Close(e->fc);
                    e->fc = 0;
                    e->state = 3;
                    if (idx < 3) data_021316b4[0] &= ~(1 << idx);
                }
                break;
            case 7:
                if (FileEntry_IsDone(e->fc) != 0) {
                    FileEntry_Close(e->fc);
                    e->fc = 0;
                    e->state = 3;
                }
                break;
            case 8:
                if (SndPlayer_FinishArchiveLoad(e->f8) != 0) e->state = 3;
                break;
            case 9:
                if (Sound_FinishCommonBankLoads(e->f4) != 0) e->state = 3;
                break;
            case 10:
                if (ItemIcon_PollLoads() != 0) e->state = 3;
                break;
            case 11:
                if (e->g1) {
                    if (ItemIcon_PollLoads() != 0) {
                        e->f8 = func_020a5278(data_0211e1ec, (u16)e->f4, 3);
                        e->g1 = 0;
                    }
                } else if (func_020a3f2c(e->f8) != 0) {
                    if (e->g0) ItemIcon_UnloadSlot(3);
                    e->state = 3;
                }
                break;
            case 12:
                if (o->f90 & 0x1000) e->state = 3;
                break;
            case 13:
                if (func_020cba64() != 0) e->state = 3;
                break;
            default:
                break;
            }
            break;
        case 0: case 3: case 4:
        default:
            break;
        }
    }
    i++;
cond1:
    if (i < o->b85) goto body1;
    i = 0;
    goto cond2;
body2:
    {
        u8 s;
        q = o->e;
        s = q[i].state;
        if (s != 0 && s != 3 && s != 4) goto out2;
        i++;
    }
cond2:
    if (i < o->b85) goto body2;
out2:
    if (i < o->b85) return;
    loc.b = o->f88;
    UiObj_CallHandler(o->f7c, &loc);
    o->b84 = 1;
}
