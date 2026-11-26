#include "types.h"

typedef struct {
    s32 f0 : 1;
    s32 f1 : 1;
} Flags;

typedef struct {
    u8 pad0[0x7c];
    u8 *ctx;
    void *h;
    u32 a84;
    u32 a88;
    u16 h8c;
    u16 h8e;
    u16 h90;
    u8 st;
    u8 pad93;
    Flags fl;
} Self;

typedef struct {
    u8 pad[0x6c];
    void **p6c;
} Ctx;

extern s32 Unit_GetProperty(void *, s32);
extern void SystemData_LoadTable(s32, s32);
extern s32 SystemData_PollLoads(void);
extern void func_020f5038(u16);
extern void func_020f5624(void);
extern void SystemData_FreeTable(s32);
extern void func_ov011_02140d24(void *);
extern void func_020a0798(s32);
extern void MapCursor_SetSuspended(s32);
extern void func_ov011_0213fd48(void *, s32);
extern void func_020e02b8(s32);
extern s32 EventScript_IsMapViewMoveDone(void);
extern s32 func_020e02d4(s32);
extern s32 MsgGroup_GetLoadState(u32);
extern void Msg_LoadGroup(u32, u32, s32);
extern void *func_020a48b0(void *);
extern void func_02099e50(void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetDataProperty(void *, s32);
extern u32 Rand_NextU32(s32);
extern void Msg_CopyRecord(u16, void *);
extern void *func_02054034(void *, void *);
extern s32 Obj_GetStateById(void *);
extern void func_02099e94(void);
extern void func_ov011_02140548(void *);
extern s32 func_ov011_02140660(void *);
extern void *PartyMenu_CreateMessageWindow(s32, s32, s32, s32, s32);
extern s32 PartyMenu_PollWindowInput(void *, s32, s32, s32);
extern s32 func_ov011_0213ff04(void *);
extern s32 PartyMenu_CopySelectedUnitToRoster(void *);
extern void MsgGroup_Unload(s32);
extern void UiObj_HideTree(void *);
extern s32 Stub_ReturnZero(void *, s32);

static inline s32 chk(void *o) {
    return (Unit_GetProperty(o, 8) & 0x200) != 0;
}

s32 PartyMenu_HandleUnitRecordActionMessage(Self *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        self->ctx = *(u8 **)msg[1];
        self->a84 = 0x30;
        self->a88 = 7;
        break;
    case 3:
        self->fl.f1 = 0;
        self->h90 = 0;
        if (self->h8c == 8 || self->h8c == 0xc) {
            if (!chk(*((Ctx *)self->ctx)->p6c)) {
                self->st = 0;
            } else {
                self->h90 = Unit_GetProperty(*((Ctx *)self->ctx)->p6c, 0x12);
                self->st = 0x12;
            }
        } else {
            self->st = 0xc;
        }
        break;
    case 6:
        *(u16 *)(self->ctx + 0x5ee) = self->h8c;
        *(u32 *)(self->ctx + 0x620) &= ~2;
        break;
    case 8:
        switch (self->st) {
        case 18:
            SystemData_LoadTable(0xb, 5);
            self->st = 0x13;
            break;
        case 19:
            if (SystemData_PollLoads() != 0) {
                func_020f5038(self->h90);
                func_020f5624();
                SystemData_FreeTable(0xb);
                func_ov011_02140d24(self->ctx);
                self->st = 0;
            }
            break;
        case 0:
            func_020a0798(0);
            MapCursor_SetSuspended(1);
            func_ov011_0213fd48(self->ctx, 0);
            func_020e02b8(0);
            self->st = 1;
            break;
        case 1:
            if (EventScript_IsMapViewMoveDone() != 0) {
                if (func_020e02d4(0) == 0) {
                    self->st = 2;
                }
            }
            break;
        case 2:
            if (MsgGroup_GetLoadState(self->a84) == 0) {
                Msg_LoadGroup(self->a88, self->a84, 1);
                self->fl.f0 = 1;
            }
            func_02099e50(func_020a48b0(*((Ctx *)self->ctx)->p6c), 0);
            self->st = 3;
            break;
        case 3:
            if (UiResource_AreLoadsComplete() != 0) {
                if (MsgGroup_GetLoadState(self->a84) == 2) {
                    self->st = 4;
                }
            }
            break;
        case 4: {
            u32 a[6];
            u32 b[4];
            u8 r4;
            u32 r;
            MI_CpuFill8(a, 0, 0x18);
            a[3] = 0;
            MI_CpuFill8(b, 0, 0x10);
            a[0] = 2;
            a[2] = 1;
            r4 = Unit_GetDataProperty(*((Ctx *)self->ctx)->p6c, 0xb5);
            r = Rand_NextU32(0);
            Msg_CopyRecord((u16)(0xbb80 + (u8)(r4 + (u8)(r % 3))), b);
            self->h = func_02054034(a, b);
            self->st = 5;
            break;
        }
        case 5:
            switch (Obj_GetStateById(self->h)) {
            case 6:
                func_02099e94();
                self->st = 6;
                break;
            case 7:
                break;
            }
            break;
        case 6:
            func_ov011_02140548(self->ctx);
            if (self->h8c == 0xc) {
                self->fl.f1 = 1;
            }
            self->st = 7;
            break;
        case 7:
            if (func_ov011_02140660(self->ctx) != 0) {
                if (self->h90 != 0) {
                    self->st = 8;
                } else {
                    self->st = 0xa;
                }
            }
            break;
        case 8:
            self->h = PartyMenu_CreateMessageWindow(0xcb97, 0, 0, 0, 0);
            self->st = 9;
            break;
        case 9:
            if (PartyMenu_PollWindowInput(&self->h, 0, 0, 0) != 0) {
                self->st = 0xa;
            }
            break;
        case 10:
            func_ov011_0213fd48(self->ctx, 1);
            self->st = 0xb;
            break;
        case 11:
            if (EventScript_IsMapViewMoveDone() != 0) {
                if (func_ov011_0213ff04(*((Ctx *)self->ctx)->p6c) != 0) {
                    func_020a0798(4);
                    if (!self->fl.f1) {
                        MapCursor_SetSuspended(0);
                    }
                    self->st = 0x10;
                }
            }
            break;
        case 12: {
            s32 r = PartyMenu_CopySelectedUnitToRoster(self->ctx);
            if (r != 0) {
                self->h8e = (r == 1) ? 0xcb9d : 0xcb7c;
                self->st = 0xe;
                self->h8c = 0xc;
                self->fl.f1 = 0;
            } else {
                self->st = 0xd;
            }
            break;
        }
        case 13:
            self->h8e = 0xcb7d;
            self->h8c = 0xa;
            self->st = 0xe;
            self->fl.f1 = 0;
            break;
        case 14:
            self->h = PartyMenu_CreateMessageWindow(self->h8e, 0, 0, 0, 0);
            self->st = 0xf;
            break;
        case 15:
            if (PartyMenu_PollWindowInput(&self->h, 0, 0, 0) != 0) {
                self->st = 0x10;
            }
            break;
        case 16:
            if (self->fl.f0) {
                MsgGroup_Unload(0x30);
                self->fl.f0 = 0;
            }
            self->st = 0x11;
            break;
        case 17:
            if (MsgGroup_GetLoadState(self->a84) == 0) {
                if (self->fl.f1) {
                    self->st = 0xc;
                } else {
                    UiObj_HideTree(self);
                    self->st = 0x14;
                }
            }
            break;
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
