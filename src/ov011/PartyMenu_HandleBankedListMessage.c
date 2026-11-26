#include "types.h"

typedef struct {
    u16 *a;
    u32 b;
    u32 c;
    s32 f0 : 1;
    s32 f1 : 1;
} Slot;

typedef struct {
    Slot s[0x90];
    u8 order[0x90];
    s16 h990;
    s16 cur;
    s16 h994;
    s16 h996;
} Bank;

typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    s32 f16 : 1;
} Fl;

typedef struct {
    s8 bank;
    s8 n;
    s8 b2;
    u8 b3;
    u8 pad4[2];
    s16 h6;
    Bank banks[8];
    u8 pad[0x440];
    Fl fl;
} St;

typedef struct {
    u8 pad[0x7c];
    u8 *f7c;
    u8 pad2[0xc4 - 0x80];
    u32 w_c4_0 : 5;
    u32 f5 : 1;
} Sub;

typedef struct {
    u8 pad[0x5ec];
    u16 h5ec;
    u8 pad2[0x5f8 - 0x5ee];
    u32 w5f8;
    u32 w5fc;
    u16 h600;
    u8 pad3[1];
    u8 b603;
    u8 pad4[0x620 - 0x604];
    u32 w620_0 : 11;
    s32 f11 : 1;
} F84;

typedef struct Obj Obj;
struct Obj {
    u8 pad[0x7c];
    Sub *sub;
    u8 pad2[4];
    F84 *f84;
    u8 f88[0x1d0 - 0x88];
    void *f1d0;
    u8 pad3[0x1dc - 0x1d4];
    void (*f1dc)(Obj *);
    void (*f1e0)(Obj *, void *);
    s32 (*f1e4)(Obj *, void *);
    u8 pad4[8];
    s32 (*f1f0)(Obj *, u32);
    u8 f1f4[4];
    u32 f1f8;
    s8 b1fc;
    u8 pad5[3];
    u16 h200;
    u16 h202;
    u8 pad6[0x211 - 0x204];
    u8 b211;
    u16 h212;
    u8 pad7[0x218 - 0x214];
    St *st;
    u32 lo : 8;
    s32 f8 : 1;
    s32 f9 : 1;
    s32 f10 : 1;
    s32 f11 : 1;
    s32 f12 : 1;
    s32 f13 : 1;
    s32 f14 : 1;
    s32 f15 : 1;
    s32 f16 : 1;
    s32 f17 : 1;
};

typedef struct { s32 type; s32 sub; s32 idx; } Msg;

extern void PartyMenu_InitConfiguredWindow(Obj *, void *);
extern void func_ov011_021348c8(Obj *, void *);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void *PartyMenu_GetSelectedEntry(Obj *);
extern void func_021121a0(void);
extern void func_021116a0(void *, u32);
extern void func_02111714(void *);
extern void func_020e639c(void);
extern void func_0211218c(void);
extern void ItemInfo_ClearStatComparison(void);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_HideById(u32);
extern void func_ov011_021349ec(Obj *, void *);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(u32);
extern s32 PartyMenu_FindBankedListTouchHit(void *, u32);
extern s32 UiList_HandleInput(void *, s32, s32, s32, u32);
extern void UiList_SendIndexedControlEvent(void *, u32);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, u32, void *);
extern s32 func_ov011_0213f1fc(s32, void *, s32, s32, s32);
extern s32 func_02101b84(void);
extern void ItemInfo_RequestRefresh(void);
extern void PartyMenu_PreviewEquipmentSelection(Obj *, s32);
extern s32 HelpWindow_IsClosed(void);
extern void func_020e0c38(u32, u32);
extern void func_020e0c78(u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Sound_PlayMenuHenseiEffect(u32);
extern void func_ov011_02138abc(Obj *);
extern void func_ov011_02138ecc(Obj *);
extern void func_020b3be0(void *, u32, u32, u32);
extern void func_020b1834(void *);
extern void func_ov011_02134638(Obj *);
extern s32 func_ov011_02139be0(Obj *);
extern s32 func_ov011_02139cd0(Obj *);
extern s32 func_ov011_02139c00(Obj *);
extern s32 func_ov011_02139d20(Obj *);
extern s32 func_ov011_02139c18(Obj *, s32);
extern void func_ov011_021392a8(Obj *);
extern void ItemInfo_ShowEquipment(s32);
extern s32 func_02111664(void *);
extern s32 func_02112928(u32, u32, u32);
extern void func_ov011_0213471c(Obj *);
extern s32 Stub_ReturnZero(Obj *, u32);

#pragma opt_propagation off
s32 PartyMenu_HandleBankedListMessage(Obj *o, Msg *m)
{
    St *st = o->st;
    s32 z = 0;

    switch (m->type) {
    case 1:
        PartyMenu_InitConfiguredWindow(o, m);
        break;
    case 3:
        func_ov011_021348c8(o, m);
        o->f12 = o->f84->f11;
        break;
    case 5:
        if (o->sub != 0) {
            HitRects_Register(o->f88);
        }
        if (o->f16) {
            o->f15 = 1;
            o->h212 = 0xcba4;
            o->lo = 4;
            *(u32 *)o->f1f4 = func_ov011_0213f1fc(o->h212, 0, 1, (u8)o->lo, 0);
            UiObj_SetHitTestEnabled(o->sub, 0);
            func_020e0c38(0x49, 0);
            func_020e0c38(0x24, 0);
        }
        break;
    case 4:
        if (o->sub != 0) {
            HitRects_Unregister(o->f88);
        }
        if (o->f12 && !o->f17) {
            if (st->b3 == 2) {
                func_021121a0();
            } else {
                func_021116a0(PartyMenu_GetSelectedEntry(o), 0);
            }
            o->f12 = 0;
        }
        if (st->b3 == 1) {
            if (!o->f12 && !o->f17) {
                func_02111714(PartyMenu_GetSelectedEntry(o));
            }
        } else if (st->b3 == 2) {
            func_020e639c();
            if (!o->f12 && !o->f17) {
                if (o->f84->h600 != 0xd) {
                    func_0211218c();
                }
            }
        } else {
            if (!o->f12 && !o->f17) {
                ItemInfo_ClearStatComparison();
            }
        }
        o->f84->f11 = o->f12;
        UiTextPanel_SetGroupOffset(2, 0, 0);
        UiTextPanel_HideById(0x24);
        if (!o->f17) {
            UiTextPanel_HideById(0x49);
        }
        break;
    case 6:
        func_ov011_021349ec(o, m);
        break;
    case 12: {
        s32 a = Pad_GetPressed();
        s32 b = Pad_GetRepeat();
        s32 c = Pad_GetHeld();
        u32 d = Touch_GetFlags();
        s32 e = -1;
        if (d & 2) {
            if (UiTextPanel_GetTouchStateById(0x24) == 3) {
                a = 2;
            } else if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                a = 0x100;
            }
        } else if (d & 5) {
            e = PartyMenu_FindBankedListTouchHit(o->f1d0, d);
            if (e != -1 && st->h6 != e) {
                b = 0x10;
                if (d & 4) {
                    a = b;
                }
            }
        }
        if (UiList_HandleInput(o->sub, a, b, c, d) != 0) {
            break;
        }
        if ((st->n > 1 && (b & 0x30)) || (a & 0x30)) {
            o->h200 = b;
            o->h202 = a;
            if (!st->fl.f16) {
                st->h6 = e;
            }
            UiList_SendIndexedControlEvent(o->sub, 0x8004);
        } else if (a & 0x100) {
            UiList_SendIndexedControlEvent(o->sub, 0x8007);
        } else if (a & 0x200) {
            UiList_SendIndexedControlEvent(o->sub, 0x8006);
        } else if (a & 0x800) {
            if (st->b3 == 1 && !st->fl.f16) {
                UiList_SendIndexedControlEvent(o->sub, 0x8003);
            }
        }
        break;
    }
    case 8: {
        s32 r = (ItemInfo_IsDetailTransitioning() == 1) ? z : 1;
        if (o->sub != 0) {
            o->sub->f5 = r;
        }
        if (o->f14) {
            UiObj_SetHitTestEnabled(o->sub, 0);
            if (PartyMenu_PollWindowInput(o->f1f4, &o->b211, 0, o->f1f8) != 0) {
                s32 q = 0;
                if (o->f1f0 != 0) {
                    q = o->f1f0(o, o->b211);
                }
                o->f14 = 0;
                if (q == 0 && !o->f15 && !o->f16) {
                    UiObj_SetHitTestEnabled(o->sub, 1);
                }
            }
            break;
        }
        if (o->f13) {
            if (func_02101b84() == 0) {
                break;
            }
            if (!o->f12 && st->b3 == 0) {
                St *s2 = o->st;
                Bank *bank = &s2->banks[s2->bank];
                u8 *sb = (u8 *)o->sub;
                s32 v;
                u16 *p;
                if (sb == 0) {
                    v = 0;
                } else {
                    v = *(s16 *)(sb + 0x9e) * (*(s16 *)(sb + 0xa6) + *(s16 *)(sb + 0xa4))
                        + (*(s16 *)(sb + 0xa8) + *(s16 *)(sb + 0xa2));
                }
                p = bank->s[bank->order[v]].a;
                if (p != 0) {
                    z = *p;
                }
                ItemInfo_RequestRefresh();
                PartyMenu_PreviewEquipmentSelection(o, z);
            }
            o->f13 = 0;
        }
        if (o->b1fc != 0) {
            if (HelpWindow_IsClosed() != 0) {
                o->b1fc = 0;
            }
            if (o->b1fc == 0 && !o->f15 && !o->f16) {
                UiObj_SetHitTestEnabled(o->sub, 1);
            }
        } else if (o->f15) {
            if (PartyMenu_PollWindowInput(o->f1f4, 0, (u8)o->lo, 0) != 0) {
                o->f15 = 0;
                o->f16 = 0;
                o->b1fc = 6;
                func_020e0c38(0x49, 1);
                func_020e0c38(0x24, 1);
            }
        }
        break;
    }
    case 13:
        switch (m->sub - 0x8000) {
        case 0:
            if (o->f1e0 != 0) {
                o->f1e0(o, m);
            }
            break;
        case 1:
            if (o->f1e4 != 0) {
                s32 r = o->f1e4(o, m);
                if (r == 2) {
                    o->f14 = 1;
                    *(u32 *)o->f1f4 = func_ov011_0213f1fc(o->h212, &o->f1f8, 1, 0, 0);
                    UiObj_SetHitTestEnabled(o->sub, z);
                }
                return r;
            }
            return 1;
        case 2: {
            Bank *bank = &st->banks[st->bank];
            Slot *e = &bank->s[bank->order[m->idx]];
            func_020e0c78(0x24, 1);
            if (st->fl.f16) {
                e->f1 = 0;
                st->fl.f16 = 0;
                func_ov011_02138abc(o);
                func_020b3be0(o->sub, st->fl.lo, st->fl.mid, 0);
                func_ov011_02138ecc(o);
                if (o->sub != 0 && o->sub->f7c != 0) {
                    func_020b1834(o->sub->f7c + 0x24);
                }
            } else {
                o->f17 = 0;
                func_ov011_02134638(o);
            }
            break;
        }
        case 3:
            Sound_PlayMenuEffect(0xb);
            o->h212 = 0xcb92;
            o->f14 = 1;
            *(u32 *)o->f1f4 = func_ov011_0213f1fc(o->h212, &o->f1f8, 1, 0, 0);
            UiObj_SetHitTestEnabled(o->sub, z);
            break;
        case 4:
            if (st->fl.f16) {
                if (o->h202 != 0) {
                    Sound_PlayMenuEffect(0xa);
                }
            } else {
                if (st->h6 == z - 1) {
                    if (o->h200 & 0x10) {
                        if (func_ov011_02139be0(o) == 0) {
                            z = func_ov011_02139cd0(o);
                        } else if (o->h202 & 0x10) {
                            z = func_ov011_02139cd0(o);
                        }
                    } else if (o->h200 & 0x20) {
                        if (func_ov011_02139c00(o) == 0) {
                            z = func_ov011_02139d20(o);
                        } else if (o->h202 & 0x20) {
                            z = func_ov011_02139d20(o);
                        }
                    }
                } else {
                    z = func_ov011_02139c18(o, st->h6);
                }
                if (z != 0) {
                    Sound_PlayMenuEffect(8);
                    func_ov011_021392a8(o);
                }
            }
            break;
        case 5:
            break;
        case 7: {
            Bank *bank;
            func_020e0c78(0x49, 1);
            if (st->b3 == 0) {
                ItemInfo_ShowEquipment(st->b2);
            }
            o->f17 = 1;
            bank = &o->st->banks[o->st->bank];
            Sound_PlayMenuEffect(8);
            o->f84->b603 = 0xf;
            o->f84->w5f8 = *bank->s[bank->order[m->idx]].a;
            o->f84->w5fc = o->f84->h5ec;
            o->f84->h600 = 0xd;
            o->f10 = 0;
            func_ov011_02134638(o);
            break;
        }
        case 6: {
            func_020e0c78(0x49, z);
            if (o->f12) {
                if (func_02111664(PartyMenu_GetSelectedEntry(o)) != 0) {
                    o->f12 = 0;
                    o->f13 = 1;
                }
            } else {
                St *s2 = o->st;
                Bank *bank = &s2->banks[s2->bank];
                u16 *p = bank->s[bank->order[m->idx]].a;
                if (p != 0) {
                    z = *p;
                }
                if (func_02112928(z, 0, 0) != 0) {
                    o->f12 = 1;
                    o->f13 = 1;
                }
            }
            if (o->f13) {
                Sound_PlayMenuEffect(0x10);
                o->b1fc = 6;
                UiObj_SetHitTestEnabled(o->sub, 0);
            }
            break;
        }
        }
        break;
    case 2:
        if (o->f1dc != 0) {
            o->f1dc(o);
        }
        func_ov011_0213471c(o);
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
