#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } Fl;
typedef struct Cfg { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } Cfg;
typedef struct Tbl { u16 v[8]; } Tbl;

extern Tbl data_ov007_021427d0;
extern u8 data_ov007_021427c8[];
extern Cfg *UiElements_BuildFromLayout(u8 *p, u32 a, u32 b, u8 *c);
extern u8 *UiElement_FindById(u8 *p, u32 n);
extern void UiList_SetItemDrawCallback(u32 a, void *b);
extern void UiText_SetMessage(u8 *e, u32 a, u32 b);
extern u32 Mem_AllocFromHeap(u32 a, u32 b, u32 c, u32 d);
extern void Mem_Free(u32 a);
extern void MenuWidget_PopulateItemIconTextList(u8 *p, u32 id);
extern BOOL MenuWidget_DrawItemIconTextListItem(u8 *p, u8 *base, u32 unused, s32 idx);
extern u32 ResourceLoad_Start(u8 *a, u32 b, u8 *c);
extern u32 func_020e524c(u32 a);
extern void ResourceLoad_RequestDestroy(u32 a);
extern void func_020b0c04(u8 *e, u32 a);
extern void UiObj_SetRect(u8 *p, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(u8 *p, Tbl *t);
extern void UiObj_ShowTree(u8 *p);
extern void UiObj_SetDrawPriority(u8 *p, u32 v);
extern void UiObj_Destroy(u8 *p);
extern void UiObj_HideTree(u8 *p);
extern s32 Stub_ReturnZero(u8 *p, u32 v);

s32 MenuWidget_HandleItemIconTextListMessage(u8 *p, u32 *m)
{
    Fl *fl = (Fl *)(p + 0x80);
    switch (m[0]) {
    case 1: {
        u16 *a = (u16 *)m[1];
        Cfg *c;
        u32 v;
        u32 id;
        p[0x7c] = 0xc;
        id = *(u32 *)(a + 2);
        if (p == 0) {
            c = 0;
        } else {
            c = UiElements_BuildFromLayout(p + 0x24, id, 4, p);
        }
        v = *(u32 *)(UiElement_FindById(p + 0x24, 8) + 0x14);
        *(u32 *)(p + 0xac) = v;
        UiList_SetItemDrawCallback(v, MenuWidget_DrawItemIconTextListItem);
        UiText_SetMessage(UiElement_FindById(p + 0x24, 9), 0x42a5, 0);
        *(u32 *)(p + 0xa8) = Mem_AllocFromHeap(5, 0x300, 5, *(u32 *)(p + 0x80) = 0);
        MenuWidget_PopulateItemIconTextList(p, a[0]);
        *(u32 *)(p + 0xb0) = ResourceLoad_Start(data_ov007_021427c8, 1, p);
        UiObj_SetRect(p, c->a, c->b, c->c, c->d);
        break;
    }
    case 7: {
        u32 r5 = func_020e524c(*(u32 *)(p + 0xb0));
        u8 *o = *(u8 **)(p + 0xac);
        u32 base;
        Tbl t;
        if (o != 0) {
            base = *(u32 *)(o + 0x7c);
        } else {
            base = 0;
        }
        func_020b0c04(UiElement_FindById((u8 *)(base + 0x24), 3), r5);
        t = data_ov007_021427d0;
        UiObj_ConfigureTransitions(p, &t);
        UiObj_ShowTree(p);
        UiObj_SetDrawPriority(p, 0x63);
        if (p != 0) {
            *(u32 *)(p + 0x70) = 0x4e20;
        }
        break;
    }
    case 5:
        fl->f0 = 1;
        break;
    case 8:
        if (fl->f1) {
            UiObj_HideTree(p);
            fl->f1 = 0;
        }
        break;
    case 6:
        fl->f3 = 1;
        if (fl->f4) {
            UiObj_Destroy(p);
        }
        break;
    case 2:
        if (*(u32 *)(p + 0xa8) != 0) {
            if (*(u32 *)(p + 0xa8) != 0) {
                Mem_Free(*(u32 *)(p + 0xa8));
            }
            *(u32 *)(p + 0xa8) = 0;
        }
        if (*(u32 *)(p + 0xb0) != 0) {
            ResourceLoad_RequestDestroy(*(u32 *)(p + 0xb0));
            *(u32 *)(p + 0xb0) = 0;
        }
        break;
    default:
        return Stub_ReturnZero(p, 0);
    }
    return 0;
}
