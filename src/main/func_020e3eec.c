#include "types.h"
extern void func_020a3924(u32);
extern void ResourceLoad_RequestDestroy(u32);
extern void UiTexture_Release(u32);
extern void MsgGroup_Unload(u32);
extern void SystemData_FreeTable(u32);
extern void func_02099e94(void);
extern void Mem_Free(u32);
extern void SndPlayer_UnloadArchive(u32);
extern void Sound_UnloadCommonBanks(u32);
extern void ItemIcon_UnloadSlot(u32);
extern void func_0206d7b8(u32);
extern void func_020cba08(void);
extern u32 data_021316c0[];

typedef struct { u8 type; u8 state; u8 b2; u8 b3; u32 f4; u32 f8; u32 fc; } E;
typedef struct { u32 f0 : 1; s32 f1 : 1; s32 f2 : 1; u32 r : 29; } F;
typedef struct {
    u8 pad0[0x80]; F f80; u8 b84; u8 b85; u8 pad1[0xe]; E e[1];
} O;

#pragma opt_strength_reduction off
void func_020e3eec(O *o) {
    E *e;
    s32 i;
    if (o == 0) return;
    if (o->f80.f2) return;
    if (o->f80.f1) return;
    i = 0;
    goto cond;
body:
    {
        e = o->e + i;
        if (e->state != 3) {
            e->f8 = 0;
            goto next;
        }
        switch (e->type) {
        case 0:
            func_020a3924(e->f8);
            break;
        case 1:
            func_020a3924(e->f8);
            if (e->fc != 0) {
                ResourceLoad_RequestDestroy(e->fc);
                e->fc = 0;
            }
            break;
        case 2:
            UiTexture_Release(e->f8);
            break;
        case 3:
            MsgGroup_Unload(e->f4);
            break;
        case 4:
            SystemData_FreeTable(e->f4);
            break;
        case 5:
            func_02099e94();
            break;
        case 6: {
            u32 k = (u16)e->f4;
            if (k < 3) {
                Mem_Free(data_021316c0[k]);
                data_021316c0[k] = 0;
            } else {
                Mem_Free(e->f8);
            }
            break;
        }
        case 7:
            Mem_Free(e->f8);
            break;
        case 8:
            SndPlayer_UnloadArchive(e->f8);
            break;
        case 9:
            Sound_UnloadCommonBanks(e->f4);
            break;
        case 10: {
            u32 v = e->f4;
            u32 hi = (u16)(v >> 16);
            u32 lo = (u16)v;
            switch (lo) {
            case 0: ItemIcon_UnloadSlot(hi); break;
            case 1: ItemIcon_UnloadSlot(3); break;
            }
            break;
        }
        case 11:
            UiTexture_Release(e->f8);
            break;
        case 12:
            func_0206d7b8(e->f8);
            break;
        case 13:
            func_020cba08();
            break;
        default:
            break;
        }
        e->f8 = 0;
    }
next:
    i++;
cond:
    if (i < o->b85) goto body;
    o->f80.f2 = 1;
}
