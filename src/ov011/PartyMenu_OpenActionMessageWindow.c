#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    s16 h10;
    s16 h12;
    u32 w14;
    u32 w18;
    u32 w1c;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
} Req;

typedef struct {
    u8 pad0[0x6c];
    u32 *w6c;
    u8 pad70[0xd0 - 0x70];
    s32 wd0;
    u8 padd4[0x5ee - 0xd4];
    u16 h5ee;
    u8 pad5f0[0x60a - 0x5f0];
    u8 b60a;
    u8 b60b;
    u8 b60c;
    u8 pad60d[0x613 - 0x60d];
    s8 b613;
    u16 hist[6];
    u32 w620;
} Self;

extern void MI_CpuFill8(void *, s32, s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetMode(s32);
extern u32 Unit_GetProperty(u32, s32);
extern void Text_SetPrimaryArgument(u32);
extern u32 ItemMenu_GetEquipmentCostTotal(void);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void Msg_CopyRecord(u32, void *);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern void Obj_RequestOpenById(s32);

s32 PartyMenu_OpenActionMessageWindow(Self *self) {
    u32 buf[4];
    Req s;
    u32 id = 0xcb77;
    s32 n;
    MI_CpuFill8(buf, 0, 0x10);
    MapCursor_SetSuspended(1);
    MapCursor_SetMode(4);
    self->b60c = 0x18;
    self->w620 &= ~0x200;
    switch (self->h5ee) {
    case 10:
        Text_SetPrimaryArgument(Unit_GetProperty(*self->w6c, 9));
        self->b60a = 0xf;
        self->b60b = 0xa;
        id += 4;
        break;
    case 11:
        Text_SetPrimaryArgument(Unit_GetProperty(*self->w6c, 9));
        self->b60a = 0x1f;
        self->b60b = 0xa;
        id += 7;
        break;
    case 8:
    case 12:
        n = self->b613;
        id = self->hist[n];
        if (n > 0) {
            self->b613 = n - 1;
            self->b60a = 0x17;
            self->b60b = 9;
        } else {
            self->b60a = 0xf;
            self->b60b = 9;
        }
        break;
    case 6:
        id = self->hist[self->b613 - 1];
        self->b60a = 0x25;
        self->b60b = 0xf;
        self->b613 = self->b613 - 1;
        if (self->b613 > 0) {
            self->b60a = 0x17;
        }
        break;
    case 20:
        Text_SetPrimaryArgument(ItemMenu_GetEquipmentCostTotal());
        id = *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc);
        if (ItemMenu_GetEquipmentCostTotal() <= id) {
            self->b60a = 0x2f;
            self->b60b = 0x35;
            self->b60c = 0x30;
            id = 0xcb71;
        } else {
            self->b60a = 0x35;
            self->b60b = 0x30;
            id = 0xcb72;
            self->w620 |= 0x200;
        }
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 7: case 9:
    case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        break;
    }
    Msg_CopyRecord(id, buf);
    MI_CpuFill8(&s, 0, 0x24);
    s.w1c = 1;
    s.w4 = 0;
    s.h10 = 0x7fff;
    s.w0 = 1;
    s.w4 = 0;
    s.w8 = 1;
    s.wc = 0;
    s.h12 = 0x10;
    s.w18 = 0;
    s.f1 = 1;
    s.f3 = 1;
    s.f0 = 1;
    self->wd0 = Obj_CreateMessageWindow(&s, buf);
    Obj_RequestOpenById(self->wd0);
    return 0x18;
}
