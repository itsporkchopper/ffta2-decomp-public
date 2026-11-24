#include "types.h"
typedef struct { u8 pad[0x9e]; s16 f9e; s16 fa0; s16 fa2; s16 fa4; s16 fa6; s16 fa8; } W;
typedef struct S { u8 pad[0x84]; u8 f : 1; } S;
typedef struct { u8 pad[0x7c]; S *f7c; S *f80; u8 b84; u8 pad85[3]; W *f88; } O;
typedef struct {
    u32 f0;
    u32 f4;
    u16 h8[0x500];
    u8 ba08;
    u8 ba09;
    u8 pada[2];
    u16 *fa0c;
    s32 fa10;
    u8 ba14[8];
    u8 ba1c[8];
} Q;
extern struct { u32 f0; u32 f4_unused; Q *f8; } data_02132410;
extern s32 ItemMenu_BuildItemList(u16 *out, s32 type);
extern void func_020b37c4(W *w, s32 a, u32 b, u32 c);
extern u32 UiList_GetVisibleRowCount(W *w);
extern void func_020b3be0(W *w, s32 a, u32 b, u32 c);
extern void ItemInfo_SetItem(u32 a);

void ItemMenu_SetItemCategory(O *o, s32 row, s32 flag)
{
    u32 cnt;
    s32 v;
    W *w;
    data_02132410.f8->fa10 = row;
    data_02132410.f8->ba08 = ItemMenu_BuildItemList(data_02132410.f8->h8, row);
    func_020b37c4(o->f88, o->f88->f9e, data_02132410.f8->ba08, 0);
    if (flag != 0) {
        data_02132410.f8->ba09 = data_02132410.f8->ba14[row];
        v = data_02132410.f8->ba1c[row];
    } else {
        w = o->f88;
        if (w == 0) {
            v = 0;
        } else {
            v = w->fa8 + w->fa2 + w->f9e * w->fa6;
        }
    }
    cnt = data_02132410.f8->ba08;
    if (v > (s32)(cnt - UiList_GetVisibleRowCount(o->f88))) {
        cnt = data_02132410.f8->ba08;
        v = cnt - UiList_GetVisibleRowCount(o->f88);
    }
    if (data_02132410.f8->ba09 >= cnt) {
        data_02132410.f8->ba09 = cnt - 1;
        data_02132410.f8->ba14[row] = data_02132410.f8->ba09;
    }
    func_020b3be0(o->f88, v, data_02132410.f8->ba09, 0);
    data_02132410.f8->fa0c = &data_02132410.f8->h8[data_02132410.f8->ba09];
    if (data_02132410.f8->f4 != 2) {
        ItemInfo_SetItem(*data_02132410.f8->fa0c);
    }
    ((S *)o)->f = 1;
    o->f7c->f = 1;
    o->f80->f = 1;
}
