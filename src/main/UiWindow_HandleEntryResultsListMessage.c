#include "types.h"
typedef struct O O;
struct O {
    u8 pad0[0x7c]; u8 b7c; u8 pad7d[3]; u16 h80; u16 h82; u16 h84; u8 pad86[0x3a];
    u32 fc0; u8 fc4[0x10]; u8 pad_d4[0];
    O *fd4;
    s32 fd8_0 : 1; s32 fd8_1 : 1; s32 fd8_2 : 1; s32 fd8_3 : 1; s32 fd8_r : 28;
    u32 fdc; u32 fe0; u32 fe4;
};
typedef struct { u32 id; u8 *p; } M;
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } R;
typedef struct { u8 pad[0x14]; O *f14; } X;
typedef struct { u16 h0; u16 pad; u32 f4; u32 f8; } I;
extern u8 gUiWindowEntryResultsListLoadDescriptors[];
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern u32 ResourceLoad_Start(void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(u32 a);
extern u32 ResourceLoad_GetSoundPlayerByKey(u32 a, s32 b);
extern u32 ResourceLoad_GetItemIconTexture(u32 a);
extern void SndPlayer_Start(u32 a, s32 b);
extern void SndPlayer_FadeVolume(u32 a, s32 b, s32 c);
extern void func_020cad60(s32 a);
extern R *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern X *UiElement_FindById(void *a, s32 b);
extern void UiList_SetItemDrawCallback(void *a, void *b);
extern void UiWindow_DrawEntryResultsListRow(void);
extern void UiImage_SetTexture(void *a, u32 b);
extern void MenuWidget_MarkRepresentativeEntryGroupFlagged(u32 a);
extern void SaveData_UpdateFlaggedEntryCount(void);
extern void MenuWidget_ApplyEntryStateFourteenTransition(u32 a);
extern void UiWindow_ApplyAndDisplayEntryResults(O *o);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(void *o);
extern u32 UiWindow_CreateEntryResultsMessageChild(u32 a);
extern void UiWindow_AnimateEntryResultCounterIndicators(O *o);
extern void UiObj_HideTree(O *o);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern void MenuGraphics_ClearEntryResultCounterChangesPending(void);
extern void UiWindow_RequestEntryResultsChildDestroy(u32 a);
extern void Mem_Free(u32 a);
extern void Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleEntryResultsListMessage(O *o, M *m)
{
    I *in;
    R *r;
    u32 k;
    u32 v;
    u32 w;
    u8 pr[2];
    switch (m->id) {
    case 1:
        in = (I *)m->p;
        *(u32 *)((u8 *)o + 0xd8) = 0;
        o->h84 = in->h0;
        o->fd8_2 = in->f4;
        o->fe0 = in->f8;
        o->fc0 = 0;
        o->fdc = 0;
        o->h80 = 0;
        o->h82 = 0x3c;
        o->b7c = 1;
        MI_CpuFill8(o->fc4, 0, 0x10);
        o->fe4 = ResourceLoad_Start(gUiWindowEntryResultsListLoadDescriptors, 2, o);
        break;
    case 7:
        func_020cad60(0);
        k = o->fe0;
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout((u8 *)o + 0x24, k, 1, o);
        }
        o->fd4 = UiElement_FindById((u8 *)o + 0x24, 0x48)->f14;
        UiList_SetItemDrawCallback(o->fd4, UiWindow_DrawEntryResultsListRow);
        v = ResourceLoad_GetItemIconTexture(o->fe4);
        if (o->fd4 != 0) {
            w = *(u32 *)((u8 *)o->fd4 + 0x7c);
        } else {
            w = 0;
        }
        UiImage_SetTexture(UiElement_FindById((u8 *)w + 0x24, 3), v);
        if (o->fd8_2) MenuWidget_MarkRepresentativeEntryGroupFlagged(o->h84);
        SaveData_UpdateFlaggedEntryCount();
        MenuWidget_ApplyEntryStateFourteenTransition(o->h84);
        UiWindow_ApplyAndDisplayEntryResults(o);
        UiObj_SetRect(o, r->h4, r->h6, r->h8, r->ha);
        UiObj_ShowTree(o);
        break;
    case 3:
        SndPlayer_Start(ResourceLoad_GetSoundPlayerByKey(o->fe4, 0x2d), 0);
        o->b7c = 3;
        break;
    case 5:
        if (o->fd8_0) o->fdc = UiWindow_CreateEntryResultsMessageChild(o->fe0);
        o->b7c = 4;
        break;
    case 8:
        if (o->h80 < 0x1e0) o->h80++;
        UiWindow_AnimateEntryResultCounterIndicators(o);
        if (o->fd8_3) {
            if (o->h82 != 0) o->h82--;
            if (o->h82 == 0) {
                UiObj_HideTree(o);
                o->b7c = 5;
            }
        }
        break;
    case 12:
        if (o->b7c != 4) break;
        if (o->fd8_3) break;
        if (o->h82 != 0) {
            o->h82--;
            break;
        }
        v = Pad_GetPressed();
        k = Touch_GetFlags();
        if (Touch_GetPos(&pr[1], &pr[0]) != 0) {
            if (k & 2) v = 3;
        }
        if ((v & 3) == 0) break;
        if (o->h80 >= 0x1e0) {
            UiObj_HideTree(o);
            o->b7c = 5;
            break;
        }
        SndPlayer_FadeVolume(ResourceLoad_GetSoundPlayerByKey(o->fe4, 0x2d), 0x1e, 0);
        o->h82 = 0x26;
        o->fd8_3 = 1;
        break;
    case 4:
        func_020cad60(1);
        MenuGraphics_ClearEntryResultCounterChangesPending();
        if (o->fdc != 0) {
            UiWindow_RequestEntryResultsChildDestroy(o->fdc);
            o->fdc = 0;
        }
        break;
    case 6:
        o->b7c = 6;
        break;
    case 2:
        if (o->fe4 != 0) {
            ResourceLoad_RequestDestroy(o->fe4);
            o->fe4 = 0;
        }
        if (o->fc0 != 0) {
            if (o->fc0 != 0) Mem_Free(o->fc0);
            o->fc0 = 0;
        }
        break;
    default:
        Stub_ReturnZero(o, 0);
        return;
    }
    return 0;
}
