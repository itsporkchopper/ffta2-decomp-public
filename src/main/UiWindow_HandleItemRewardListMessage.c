#include "types.h"
typedef struct { u8 pad[0x24]; u8 b24[0x58]; u8 b7c; u8 pad7d[3]; u16 h80; u16 h82; u8 b84; u8 pad85[11]; u32 f90; u8 f94[0xc]; u32 fa0; u32 fa4; } O;
typedef struct { u32 id; u32 *p; } M;
extern u8 gUiWindowItemRewardListLoadDescriptors[];
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern u32 ResourceLoad_Start(void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(u32 a);
extern void UiWindow_SelectAndRequestItemRewards(O *o);
extern void UiWindow_UpdateItemRewardList(O *o);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(void *o);
extern void Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleItemRewardListMessage(O *o, M *m)
{
    switch (m->id) {
    case 1:
        o->fa0 = m->p[0];
        o->h80 = 0;
        o->h82 = 0;
        o->b84 = 0;
        o->f90 = 0;
        MI_CpuFill8(o->f94, 0, 0xc);
        o->b7c = 1;
        o->fa4 = ResourceLoad_Start(gUiWindowItemRewardListLoadDescriptors, 4, o);
        break;
    case 7:
        UiWindow_SelectAndRequestItemRewards(o);
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        break;
    case 5:
        o->b7c = 3;
        break;
    case 8:
        UiWindow_UpdateItemRewardList(o);
        break;
    case 6:
        o->b7c = 6;
        break;
    case 2:
        if (o->fa4 != 0) {
            ResourceLoad_RequestDestroy(o->fa4);
            o->fa4 = 0;
        }
        break;
    default:
        Stub_ReturnZero(o, 0);
        return;
    }
    return 0;
}
