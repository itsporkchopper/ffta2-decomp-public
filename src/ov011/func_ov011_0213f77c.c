#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    u32 *p6c;
    u8 pad70[0xcc - 0x70];
    s32 hcc;
    u8 padd0[0x5ee - 0xd0];
    u16 h5ee;
    u16 h5f0;
    s32 w5f4;
    s32 w5f8;
    s32 w5fc;
    u8 pad600[2];
    u8 b602;
    u8 pad603;
    u8 b604;
    u8 b605;
    u8 pad606[0x612 - 0x606];
    u8 b612;
    s8 b613;
    u16 h614[2];
    u8 pad618[0x620 - 0x618];
    s32 f0 : 1;
    s32 f1 : 4;
    s32 f5 : 1;
    s32 f6 : 2;
    s32 f8 : 1;
} Self;

extern s32 Obj_GetStateById(s32);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetPressed(void);
extern s32 func_ov011_0213ea98(Self *, u32);
extern s32 func_0208ac10(void);
extern s32 func_020e115c(void);
extern s32 func_020e1190(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void func_020a2ae8(s32);
extern void func_020e10c8(void);
extern void func_020e02b8(s32);
extern void UiTextPanel_HideById(s32);
extern void func_020a0670(s32);
extern void Obj_RequestCloseById(s32);
extern s32 func_02053aa8(s32);
extern s32 func_0205395c(s32);
extern void Obj_ClearCurrentById(s32);
extern s32 SaveData_GetFlag(s32);
extern void SaveData_SetFlag(s32, s32);
extern void func_020a0798(s32);
extern void func_020e0bfc(s32, s32);
extern s32 Unit_GetProperty(u32, s32);
extern void func_ov011_0213dc54(Self *);
extern void Msg_LoadGroup(s32, s32, s32);
extern void func_ov011_0213d3b8(Self *, s32);
extern u16 data_02131b86;

static inline BOOL chk(u32 r, s32 n, u32 m) {
    return (Unit_GetProperty(r, n) & m) != 0;
}

s32 func_ov011_0213f77c(Self *self) {
    s32 r4;
    u32 r6;
    s32 t;
    u32 v;
    switch (Obj_GetStateById(self->hcc)) {
    case 3:
        r4 = func_ov011_0213ea98(self, (u16)(Pad_GetRepeat() & 0x300));
        if (func_0208ac10() == 0 || func_0208ac10() == 4 || func_0208ac10() == 6) {
            if (r4 == 0xb) {
                if (func_020e115c() != 0 || func_020e1190() != 0) {
                    r6 = Pad_GetPressed();
                    if (Touch_GetFlags() & 2) {
                        if (UiTextPanel_GetTouchStateById(0x23) == 3) {
                            r6 = 0x400;
                        }
                    }
                    if (r6 & 0x400) {
                        if (self->f8) {
                            func_020a2ae8(10);
                        } else {
                            func_020a2ae8(1);
                            self->h5ee = 0x12;
                            self->w5f4 = -1;
                            self->w5f8 = -1;
                            self->w5fc = -1;
                            func_020e10c8();
                            func_020e02b8(0);
                            UiTextPanel_HideById(0x26);
                            UiTextPanel_HideById(0x23);
                            func_020a0670(1);
                            Obj_RequestCloseById(self->hcc);
                        }
                    }
                }
            }
        }
        return r4;
    case 7:
        if (func_020e1190() != 0 || func_020e115c() != 0) {
            self->h5ee = func_02053aa8(self->hcc);
            if (func_0205395c(self->hcc) != 0) {
                Obj_ClearCurrentById(self->hcc);
            }
            switch (self->h5ee) {
            case 5:
                if (SaveData_GetFlag(0x46) == 0) {
                    self->b612 = 4;
                    self->h5f0 = 0xcb7f;
                    SaveData_SetFlag(0x46, 1);
                    self->b602 = 0x1b;
                    func_020a2ae8(1);
                    func_020a0798(0);
                    func_020e0bfc(0x23, 0);
                    func_020e10c8();
                    return 0x19;
                }
                break;
            case 8:
            case 12:
                self->b613 = 0;
                self->h614[self->b613] = 0xcb77;
                if (chk(*self->p6c, 8, 0x200)) {
                    self->b613 = self->b613 + 1;
                    self->h614[self->b613] = 0xcb96;
                    v = Unit_GetProperty(*self->p6c, 0x12) + 0x1770;
                    data_02131b86 = v;
                    func_ov011_0213dc54(self);
                    Msg_LoadGroup(8, self->b605 = 6, 1);
                }
                break;
            }
            switch (self->h5ee) {
            case 7:
            case 8:
            case 10:
            case 11:
            case 12:
                t = 1;
                break;
            default:
                t = 0;
                break;
            }
            if (t) {
                self->f0 = 0;
            }
            if (!self->f0) {
                func_020e10c8();
            }
            UiTextPanel_HideById(0x26);
            UiTextPanel_HideById(0x23);
            func_020a2ae8(1);
            Obj_RequestCloseById(self->hcc);
        }
        break;
    case 8:
        if (func_020e1190() != 0 || func_020e115c() != 0) {
            self->h5ee = func_02053aa8(self->hcc);
            switch (self->h5ee) {
            case 3:
            case 5:
            case 6:
                if (chk(*self->p6c, 8, 0x200)) {
                    if (func_0205395c(self->hcc) != 0) {
                        Obj_ClearCurrentById(self->hcc);
                    }
                    func_020e10c8();
                    return 0xc;
                }
                break;
            }
            func_020a2ae8(10);
        }
        break;
    case 9:
        if (func_020e1190() != 0 || func_020e115c() != 0) {
            self->h5ee = 0;
            if (!self->f5) {
                func_020a2ae8(10);
            } else {
                func_020a2ae8(4);
                Obj_RequestCloseById(self->hcc);
                func_020e10c8();
                self->f0 = 0;
                if (func_0208ac10() == 0 || func_0208ac10() == 4) {
                    func_ov011_0213d3b8(self, 1);
                }
                if (func_0205395c(self->hcc) != 0) {
                    Obj_ClearCurrentById(self->hcc);
                }
                if (func_0208ac10() != 3 && func_0208ac10() != 6) {
                    self->b602 = 0x35;
                    self->b604 = 2;
                    return 7;
                }
            }
        }
        break;
    case 5:
        switch (self->h5ee) {
        case 0:
            return 0x12;
        case 8:
        case 12:
            return 0x16;
        case 10:
        case 11:
            return 0x17;
        default:
            return 0xf;
        }
    }
    return 0xb;
}
