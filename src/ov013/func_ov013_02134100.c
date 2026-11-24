#include "types.h"

typedef struct { u16 f0; u16 pad2; u16 f4; u16 pad6; u16 f8; u16 fa; s32 fc; s32 f10; s32 f14; s32 f18; s32 f1c; } G;
typedef struct { s32 f0; } H;
typedef struct { u8 p[4]; s32 f4; } Q;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;

/* Declared as its first 8 bytes; the later fields go through the full
   layout G. Accesses past the declared size alias every global, which
   keeps the ROM's store order against data_ov013_0213d16c/d14c/d168. */
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } G8;
extern G8 gWirelessSession;
#define GF (*(G *)&gWirelessSession)
extern s32 data_ov013_0213d16c;
extern s32 data_ov013_0213d14c;
extern s32 data_ov013_0213d168;
extern u8 data_ov013_0213d1a0[];
extern u8 gWirelessSendPacket[];
extern s32 data_ov013_0213c20c[];
extern H data_ov013_0213d170;
extern s8 data_ov013_0213d18d;
extern s8 data_ov013_0213d18c;
extern s8 data_ov013_0213d18e;
extern s8 data_ov013_0213d18f;
extern s8 data_02129a6b;
extern s8 data_ov013_02138201;
extern s8 data_ov013_02138200;
extern Q *data_ov013_0213d190;

extern u16 func_ov013_02136b54(void);
extern void func_ov013_021359d4(void);
extern void func_ov013_02136734(void *f);
extern void func_ov013_0213563c(s32 a);
extern void func_0201ddf0(void *self, void *f);
extern void Task_SetPostCallback(void *self, void *f);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 func_ov013_02134024(void *self, s32 id);
extern void UiTextPanel_Show(s32 a, s32 b, s32 c, s32 d);
extern void func_02057458(s32 a);
extern s32 WH_GetSystemState(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 a);
extern s32 Pad_GetPressed(void);
extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32 a);
extern void UiTextPanel_SetNormalBrightnessById(s32 a, s32 b);
extern s32 func_020574cc(void);
extern void func_020539bc(s32 a, s32 b);
extern void UiObj_SetVisible(s32 a, s32 b);
extern s32 func_ov013_0213320c(s32 a);
extern s32 func_ov013_02133340(s32 a);
extern void func_ov013_021333c4(void);
extern s32 func_ov013_021333f0(s32 a);
extern s32 func_ov013_021334c4(void);
extern s32 func_ov013_02133584(s32 a, s32 b);
extern s32 func_ov013_021338fc(s32 a, s32 b);
extern s32 func_ov013_02135678(void);
extern void WirelessManager_Reset(void);
extern void func_ov013_021350f8(void);
extern void func_ov013_02135d7c(void);
extern void func_02057478(s32 a);
extern void UiTextPanel_HideById(s32 a);
extern void Obj_CloseAndDestroy(void *self, void *p, s32 c);
extern void func_ov013_02132fc0(void);
extern void func_ov013_02133f30(void);
extern void func_ov013_02133fa0(void);

void func_ov013_02134100(Self *self)
{
    s32 h;
    s32 r7;
    s32 r8;
    s32 i;

    GF.fa = func_ov013_02136b54();
    GF.f18 = 0;
    gWirelessSession.f0 = 0;
    GF.f8 = 0;
    data_ov013_0213d16c = -1;
    data_ov013_0213d14c = 0;
    GF.f1c = 0;
    GF.fc = 0;
    GF.f10 = 0;
    gWirelessSession.f4 = 0;
    data_ov013_0213d168 = 1;
    func_ov013_021359d4();
    func_ov013_02136734(func_ov013_02132fc0);
    func_ov013_0213563c(0x400563);
    func_0201ddf0(self, func_ov013_02133f30);
    Task_SetPostCallback(self, func_ov013_02133fa0);
    MI_CpuFill8(data_ov013_0213d1a0, 0, 0x40);
    MI_CpuFill8(gWirelessSendPacket, 0, 0x20);
    i = 0;
    goto c0;
b0:
    data_ov013_0213c20c[i] = 0;
    i++;
c0:
    if (i < 0x10) goto b0;
    data_ov013_0213d170.f0 = 0;
    h = func_ov013_02134024(self, 0xcb99);
    UiTextPanel_Show(0, 1, 0x23de, 0);
    func_02057458(1);
    self->cb(1);
    data_ov013_0213d18d = 0;
    data_ov013_0213d18c = 0;
    r7 = 1;
    for (;;) {
        if (WH_GetSystemState() == 8) {
            WirelessManager_Finalize();
            r7 = 0;
            Wireless_SetPhase(r7);
            self->cb(1);
            goto next;
        }
        if (data_ov013_0213d18d == 0) {
            r8 = Pad_GetPressed();
            if (Touch_GetFlags() & 2) {
                if (UiTextPanel_GetTouchStateById(1) == 3) r8 = 2;
            }
            if (r8 & 2) {
                UiTextPanel_SetNormalBrightnessById(1, 0);
                data_02129a6b = 2;
            }
        }
        if (func_020574cc() == 1) {
            UiTextPanel_SetNormalBrightnessById(1, 0);
            data_02129a6b = 2;
        }
        if (data_02129a6b == 2) {
            if (data_ov013_0213d18e != 6 && data_ov013_0213d18e != 5 && data_ov013_0213d18e != 4) {
                UiTextPanel_SetNormalBrightnessById(1, 0);
                data_ov013_0213d18e = 2;
            }
            break;
        } else if (data_ov013_0213d18c == 0 && GF.f8 >= 0x960) {
            data_ov013_0213d18e = 3;
            UiTextPanel_SetNormalBrightnessById(1, 0);
            break;
        }
        data_ov013_02138200++;
        if (data_ov013_02138200 >= 0x2d) {
            data_ov013_02138201 = (data_ov013_02138201 + 1) & 1;
            data_ov013_02138200 = 0;
        }
        func_020539bc(h, (u8)data_ov013_02138201);
        if (WH_GetSystemState() == 3) {
            self->cb(1);
            goto next;
        }
        if (data_ov013_0213d168 == 1 && GF.f1c != 3) {
            self->cb(1);
            goto next;
        }
        switch (GF.f1c) {
        case 0:
            UiObj_SetVisible(data_ov013_0213d190->f4, 1);
            func_ov013_0213320c(r7);
            break;
        case 1:
            r7 = func_ov013_02133340(GF.f14);
            break;
        case 2:
            func_ov013_021333c4();
            break;
        case 3:
            r7 = func_ov013_021333f0(GF.f14);
            break;
        case 4:
            if (func_ov013_021334c4() != 0) data_02129a6b = 2;
            r7 = (r7 + 1) & 1;
            break;
        case 5:
            r7 = func_ov013_02133584(0xb4, 0xf0);
            if (data_ov013_0213d18e != 1) goto join;
            goto done;
        case 6:
            r7 = func_ov013_021338fc(0x78, 0xf0);
            if (data_ov013_0213d18e == 1) goto done;
            break;
        }
    join:
        self->cb(1);
    next:
        gWirelessSession.f0++;
    }
done:
    if (func_ov013_02135678() == 0x14 || func_ov013_02135678() == 0xc) {
        data_ov013_0213d18e = 5;
    }
    if (WH_GetSystemState() == 9 || WH_GetSystemState() == 10) {
        WirelessManager_Reset();
        for (;;) { if (WH_GetSystemState() == 1) break; self->cb(1); }
    }
    func_0201ddf0(self, 0);
    Task_SetPostCallback(self, 0);
    if (WH_GetSystemState() == 2) func_ov013_021350f8();
    WirelessManager_Finalize();
    for (;;) { if (WH_GetSystemState() == 1) break; self->cb(1); }
    func_ov013_02135d7c();
    if (func_020574cc() != 0) {
        data_ov013_0213d18e = 6;
        func_02057478(2);
        self->cb(1);
        func_02057478(0);
    }
    func_02057458(0);
    UiObj_SetVisible(data_ov013_0213d190->f4, 0);
    UiTextPanel_HideById(1);
    Obj_CloseAndDestroy(self, &h, 0);
    data_ov013_0213d18f = 1;
    for (;;) self->cb(1);
}
