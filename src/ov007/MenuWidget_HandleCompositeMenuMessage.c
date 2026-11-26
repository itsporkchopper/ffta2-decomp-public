#include "types.h"

typedef struct Ev { u32 f0; u32 f4; u32 f8; } Ev;
typedef struct In {
    u8 f0;
    u8 pad1;
    u16 f2;
    s32 f4_0 : 1;
    s32 f4_1 : 1;
    s32 f4_rest : 30;
} In;

typedef struct Msg {
    u8 f0, f1, f2, pad3;
    u16 f4, pad6;
    u32 f8, fc;
    u32 f10, f14, f18, f1c;
} Msg;

typedef struct O {
    u8 pad0[0x78];
    u32 f78;
    u8 f7c;
    u8 pad7d[3];
    s32 f80_0 : 1;
    s32 f80_1 : 1;
    s32 f80_2 : 1;
    s32 f80_3 : 1;
    s32 f80_4 : 1;
    u32 f80_rest : 27;
    u8 f84;
    u8 f85;
    u16 f86;
    u8 f88;
    u8 f89;
    u8 pad8a[0xd0 - 0x8a];
    u8 fd0;
    u8 fd1;
    s16 fd2;
    u16 fd4;
    u8 padd6[0xe8 - 0xd6];
    void *fe8;
    void *fec;
    void *ff0;
    void *ff4;
    void *ff8;
    s32 fc_0 : 1;
    s32 fc_1 : 1;
    s32 fc_2 : 1;
    s32 fc_3 : 1;
    s32 fc_4 : 1;
    s32 fc_5 : 1;
    s32 fc_6 : 1;
    u32 fc_rest : 25;
    void *f100;
} O;

extern struct { u8 f0; u8 f1; u8 pad[10]; void *fc; } data_ov007_02142970;

extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern u32 func_ov007_0213ca5c(void *o, u32 a, u32 b, u32 c);
extern void UiObj_ShowTree(void *o);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 func_ov007_021362d0(u32 a, u32 b);
extern void func_ov007_0213cbf0(void *o, void *a, void *b);
extern void func_ov007_0213b2e4(void *a, void *b);
extern void MenuWidget_RefreshContentLists(void *a);
extern void MenuWidget_SetNumberRowValue(void *a, u32 b);
extern void MenuWidget_UpdateNumberRowImage(void *a, u32 b);
extern void MenuWidget_Dismiss(void *a);
extern void *func_ov007_02139504(u32 a, u32 b);
extern void *func_ov007_0213bb5c(u8 a, u8 b, u16 c, u32 d, u32 e, u8 f, u32 g, u32 h, u32 i);
extern void *MenuWidget_CreateNumberRow(u32 a, u32 b);
extern void *MenuWidget_CreateHitRegion(void);
extern u32 MenuWidget_IsReady(void *a);
extern void func_ov007_0213c4f0(void *o, u32 k);
extern void func_ov007_0213c610(void *o);
extern void MenuWidget_CloseTree(void *a);
extern void *MenuWidget_PollClosedObject(void *a);
extern void UiObj_HideTree(void *o);
extern void MenuWidget_HandleCompositeMenuInput(void *o);
extern void UiObj_Destroy(void *o);
extern void ResourceLoad_RequestDestroy(void *a);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 MenuWidget_HandleCompositeMenuMessage(O *o, Ev *ev)
{
    switch (ev->f0) {
    case 1: {
        In *in = (In *)ev->f4;
        data_ov007_02142970.fc = o;
        o->f7c = 4;
        *(u32 *)((u8 *)o + 0x80) = 0;
        o->f85 = 0;
        o->fe8 = 0;
        o->fec = 0;
        o->ff0 = 0;
        o->ff4 = 0;
        o->ff8 = 0;
        o->f100 = 0;
        o->fc_0 = 0;
        o->fc_1 = 0;
        o->fc_2 = 1;
        o->fc_3 = in->f4_0;
        o->fc_4 = in->f4_1;
        o->fd4 = 0;
        o->fc_5 = 0;
        o->fc_6 = 0;
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        if (func_ov007_0213ca5c(o, in->f0, in->f2, ev->f8) == 0) {
            UiObj_ShowTree(o);
        }
        break;
    }
    case 7: {
        Msg m;
        if (o->fc_1) {
        MI_CpuFill8(&m, 0, 0x20);
        if (o->f88 >= o->f89) {
            o->f88 = o->f89 - 1;
        }
        m.f0 = 0;
        m.f1 = o->f84;
        m.f2 = func_ov007_021362d0(o->f84, o->f88);
        m.f4 = o->f86;
        func_ov007_0213cbf0(o, &m.f8, &m.fc);
        m.f18 = 0;
        if (o->fd0 != 9) {
            m.f18 = (u32)o + 0xb0;
        }
        m.f14 = (u32)o + 0x92;
        m.f1c = (u32)o->f100;
        func_ov007_0213b2e4(o->fec, &m);
        MenuWidget_RefreshContentLists(o->fec);
        if (o->ff0 != 0) {
            MenuWidget_SetNumberRowValue(o->ff0, o->f89);
            MenuWidget_UpdateNumberRowImage(o->ff0, o->f88);
        }
        o->fc_1 = 0;
        } else {
            UiObj_ShowTree(o);
        }
        break;
    }
    case 3: {
        u8 r4;
        u32 h;
        u32 d, e;
        r4 = func_ov007_021362d0(o->f84, o->f88);
        h = 0;
        o->f85 = h;
        if (o->fe8 != 0) {
            MenuWidget_Dismiss(o->fe8);
        }
        o->fe8 = func_ov007_02139504(o->f84, o->f86);
        if (!o->fc_4) {
            if (o->fec != 0) {
                MenuWidget_Dismiss(o->fec);
            }
            func_ov007_0213cbf0(o, &d, &e);
            if (o->fd0 != 9) {
                h = (u32)o + 0xb0;
            }
            o->fec = func_ov007_0213bb5c(o->f84, r4, o->f86, d, e, *((u8 *)o + 0x91), (u32)o + 0x92, h, (u32)o->f100);
            if (o->f89 > 1) {
                if (o->ff0 != 0) {
                    MenuWidget_Dismiss(o->ff0);
                }
                o->ff0 = MenuWidget_CreateNumberRow(o->f89, o->f88);
            }
            if (o->fc_3) {
                if (o->ff4 != 0) {
                    MenuWidget_Dismiss(o->ff4);
                }
                o->ff4 = MenuWidget_CreateHitRegion();
            }
        }
        if (o != 0) {
            o->f78 &= ~0x80;
        }
        break;
    }
    case 8:
        if (!o->fc_1) {
            if (!o->f80_0) {
                u32 v = 1;
                if (o->fe8 != 0 && MenuWidget_IsReady(o->fe8) == 0) v = 0;
                if (o->fec != 0 && MenuWidget_IsReady(o->fec) == 0) v = 0;
                if (o->ff0 != 0 && MenuWidget_IsReady(o->ff0) == 0) v = 0;
                if (o->ff4 != 0 && MenuWidget_IsReady(o->ff4) == 0) v = 0;
                o->f80_0 = v;
            }
            if (o->fd4 != 0) {
                o->fd4--;
                if (o->fd4 == 0) {
                    func_ov007_0213c4f0(o, o->fd1);
                }
            } else if (o->ff8 != 0) {
                func_ov007_0213c610(o);
            } else if (o->f80_1) {
                if (o->fe8 != 0) MenuWidget_CloseTree(o->fe8);
                if (o->fec != 0) MenuWidget_CloseTree(o->fec);
                if (o->ff0 != 0) MenuWidget_CloseTree(o->ff0);
                if (o->ff4 != 0) MenuWidget_CloseTree(o->ff4);
                o->f80_1 = 0;
                o->fc_0 = 1;
            } else if (o->fc_0) {
                if (o->fe8 != 0) o->fe8 = MenuWidget_PollClosedObject(o->fe8);
                if (o->fec != 0) o->fec = MenuWidget_PollClosedObject(o->fec);
                if (o->ff0 != 0) o->ff0 = MenuWidget_PollClosedObject(o->ff0);
                if (o->ff4 != 0) o->ff4 = MenuWidget_PollClosedObject(o->ff4);
                if (o->fe8 == 0 && o->fec == 0 && o->ff0 == 0 && o->ff4 == 0) {
                    o->fc_0 = 0;
                    UiObj_HideTree(o);
                }
            }
        }
        break;
    case 12:
        if (o->fc_2 && !o->fc_1 && !o->fc_4 && o->fd4 == 0) {
            MenuWidget_HandleCompositeMenuInput(o);
        }
        break;
    case 16:
        o->fd2 = ev->f4;
        break;
    case 17:
        o->fd2 = -1;
        break;
    case 4:
        if (o != 0) {
            o->f78 |= 0x80;
        }
        break;
    case 6:
        o->f80_3 = 1;
        if (o->f80_4) {
            UiObj_Destroy(o);
            o->f80_4 = 0;
        }
        break;
    case 2:
        data_ov007_02142970.fc = 0;
        if (o->fe8 != 0) {
            UiObj_Destroy(o->fe8);
            o->fe8 = 0;
        }
        if (o->fec != 0) {
            UiObj_Destroy(o->fec);
            o->fec = 0;
        }
        if (o->ff0 != 0) {
            UiObj_Destroy(o->ff0);
            o->ff0 = 0;
        }
        if (o->ff4 != 0) {
            UiObj_Destroy(o->ff4);
            o->ff4 = 0;
        }
        if (o->f100 != 0) {
            ResourceLoad_RequestDestroy(o->f100);
            o->f100 = 0;
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
