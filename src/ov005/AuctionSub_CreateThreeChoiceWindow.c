#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 h14;
    s16 h16;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    u8 pad28[0x10];
    u8 b38;
    u8 pad39[0xf];
    u32 f48;
} S;

typedef struct { u8 cnt; u8 pad[3]; u32 arr[0x100]; u32 arr2[0x40]; } Z;
extern u8 *gAuctionSub;

extern u8 *Auction_GetSavedState(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void Msg_GetString(u32, void *, void *);
extern void *Obj_CreateListWindow(void *, void *);
extern s32 AuctionSub_UpdateChoiceHelpState(void);
extern s32 SaveData_GetFlag(u32);
extern void Obj_DisableChoiceById(void *, u32);
extern void Obj_RequestOpenById(void *);

void *AuctionSub_CreateThreeChoiceWindow(u32 a)
{
    S s;
    Z *z;
    u8 *g;
    void *h;
    s32 r;

    g = gAuctionSub;
    z = (Z *)(g + 0x484);
    Auction_GetSavedState();
    MI_CpuFill8(&s, 0, 0x4c);
    s.f24 = 0;
    s.f0 = 0;
    s.f4 = 1;
    s.f8 = 2;
    s.fc = 3;
    s.f10 = 0;
    s.h14 = 0;
    s.h16 = -6;
    s.b1a = 0;
    s.b1b = a;
    s.f20 = 0xb;
    s.b38 = 0x48;
    s.f48 |= 8;
    MI_CpuFill8(z, 0, 0x510);
    Msg_GetString(0x3e84, &z->arr[s.b1a], (u8 *)z->arr + 0x400);
    s.b1a++;
    Msg_GetString(0x3e85, &z->arr[s.b1a], (u8 *)z->arr + 0x400);
    s.b1a++;
    Msg_GetString(0x3e86, &z->arr[s.b1a], (u8 *)z->arr + 0x400);
    s.b1a++;
    z->cnt = s.b1a;
    h = Obj_CreateListWindow(&s, z);
    r = AuctionSub_UpdateChoiceHelpState();
    if (SaveData_GetFlag(0x4a) == 0) {
        Obj_DisableChoiceById(h, 1);
        Obj_DisableChoiceById(h, 2);
    }
    if (r != 0) {
        Obj_DisableChoiceById(h, 0);
    }
    Obj_RequestOpenById(h);
    return h;
}
