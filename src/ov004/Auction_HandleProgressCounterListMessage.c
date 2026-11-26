#include "types.h"

typedef struct {
    u8 pad[0xc4];
    u32 p0 : 4;
    s32 b4 : 1;
    s32 b5 : 1;
    u32 b6 : 1;
} Sub;

typedef struct {
    u8 pad[0x7c];
    Sub *f7c;
} Obj;

typedef struct {
    u16 v[10];
    u8 pad[0x8c];
    u8 x0 : 1;
    u8 x1 : 1;
    u8 x2 : 1;
    u8 x3 : 1;
    u8 x4 : 1;
    u8 x5 : 1;
    u8 x6 : 1;
    u8 x7 : 1;
    u8 y0 : 1;
    u8 y1 : 1;
    u8 y2 : 1;
} Tbl;

typedef struct Gs_ {
    u8 pad[0xd60];
    s8 d60;
    u8 pad2[0xd];
    s8 a6e[10];
    s8 a78[10];
} Gs;

typedef struct {
    u8 pad[8];
    u8 *g;
} Glob;

extern struct { u8 pad[8]; u8 *g; } gAuction;
extern s32 Stub_ReturnZero(Obj *, s32);
extern void UiObj_SetRect(Obj *, s32, s32, s32, s32);
extern void *UiElements_BuildFromLayout(void *, void *, s32, void *);
extern void *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiObj_ShowTree(Obj *);
extern void Auction_DrawProgressCounterListItem(void);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void UiList_HandleInput(void *, s32, s32, s32, s32);
extern Tbl *func_020e89a0(void);
extern void Auction_PlaySound(s32);

#define GS8(off) (*(s8 *)(gAuction.g + (off)))

typedef struct {
    u8 pad[8];
    u8 *ctx2;
} X;

s32 Auction_HandleProgressCounterListMessage(Obj *o, s32 *msg)
{
    switch (msg[0]) {
    case 1: {
        void *r;
        void *it;
        void *arg = *(void **)(gAuction.g + 0x2c);
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout((u8 *)o + 0x24, arg, 6, o);
        }
        {
            s16 *q = r;
            UiObj_SetRect(o, q[2], q[3], (u16)q[4], (u16)q[5]);
        }
        it = UiElement_FindById((u8 *)o + 0x24, 0x15);
        o->f7c = *(Sub **)((u8 *)it + 0x14);
        if (o->f7c != 0) o->f7c->b6 = 1;
        UiList_SetItemDrawCallback(o->f7c, Auction_DrawProgressCounterListItem);
        UiObj_ShowTree(o);
        break;
    }
    case 12: {
        s32 a = Pad_GetPressed();
        s32 b = Touch_GetFlags();
        s32 c, d;
        if (o->f7c->b4 && o->f7c->b5 && (b & 2)) {
            if (UiTextPanel_GetTouchStateById(0x81) == 3) a = 2;
        }
        c = Pad_GetRepeat();
        d = Pad_GetHeld();
        UiList_HandleInput(o->f7c, a, c, d, b);
        break;
    }
    case 13:
        switch (msg[1]) {
        case 0x8001:
            if (GS8(0xd60) != 0) GS8(0xd61) = 1;
            break;
        case 0x8002:
            if (GS8(0xd60) != 0) GS8(0xd61) = 1;
            break;
        }
        break;
    case 4:
    case 5:
        break;
    case 8: {
        u8 *lim = *(u8 **)(gAuction.g + 0x95c);
        Tbl *t;
        u16 *m;
        s32 changed, found;
        *(volatile s8 *)(gAuction.g + 0xd62) = GS8(0xd62) + 1;
        if ((GS8(0xd62) & 0xf) == 0) {
            t = func_020e89a0();
            changed = 0;
            found = changed;
            m = (u16 *)(gAuction.g + 0x9f4);
    if (!found && t->v[0] < m[0]) {
        t->v[0] = t->v[0] + 1;
        if (t->v[0] > 999) t->v[0] = 999;
        if (!(lim[0] > t->v[0]) && !t->x1) {
            GS8(0xd64 + 0) = 1;
        }
        if (GS8(0xd6e + 0) == 0) {
            found = 1;
            GS8(0xd6e + 0) = found;
        }
        changed = 1;
    }
    if (!found && t->v[1] < m[1]) {
        t->v[1] = t->v[1] + 1;
        if (t->v[1] > 999) t->v[1] = 999;
        if (!(lim[4] > t->v[1]) && !t->x2) {
            GS8(0xd64 + 1) = 1;
        }
        if (GS8(0xd6e + 1) == 0) {
            found = 1;
            GS8(0xd6e + 1) = found;
        }
        changed = 1;
    }
    if (!found && t->v[2] < m[2]) {
        t->v[2] = t->v[2] + 1;
        if (t->v[2] > 999) t->v[2] = 999;
        if (!(lim[8] > t->v[2]) && !t->x3) {
            GS8(0xd64 + 2) = 1;
        }
        if (GS8(0xd6e + 2) == 0) {
            found = 1;
            GS8(0xd6e + 2) = found;
        }
        changed = 1;
    }
    if (!found && t->v[3] < m[3]) {
        t->v[3] = t->v[3] + 1;
        if (t->v[3] > 999) t->v[3] = 999;
        if (!(lim[12] > t->v[3]) && !t->x4) {
            GS8(0xd64 + 3) = 1;
        }
        if (GS8(0xd6e + 3) == 0) {
            found = 1;
            GS8(0xd6e + 3) = found;
        }
        changed = 1;
    }
    if (!found && t->v[4] < m[4]) {
        t->v[4] = t->v[4] + 1;
        if (t->v[4] > 999) t->v[4] = 999;
        if (!(lim[16] > t->v[4]) && !t->x5) {
            GS8(0xd64 + 4) = 1;
        }
        if (GS8(0xd6e + 4) == 0) {
            found = 1;
            GS8(0xd6e + 4) = found;
        }
        changed = 1;
    }
    if (!found && t->v[5] < m[5]) {
        t->v[5] = t->v[5] + 1;
        if (t->v[5] > 999) t->v[5] = 999;
        if (!(lim[20] > t->v[5]) && !t->x6) {
            GS8(0xd64 + 5) = 1;
        }
        if (GS8(0xd6e + 5) == 0) {
            found = 1;
            GS8(0xd6e + 5) = found;
        }
        changed = 1;
    }
    if (!found && t->v[6] < m[6]) {
        t->v[6] = t->v[6] + 1;
        if (t->v[6] > 999) t->v[6] = 999;
        if (!(lim[24] > t->v[6]) && !t->x7) {
            GS8(0xd64 + 6) = 1;
        }
        if (GS8(0xd6e + 6) == 0) {
            found = 1;
            GS8(0xd6e + 6) = found;
        }
        changed = 1;
    }
    if (!found && t->v[7] < m[7]) {
        t->v[7] = t->v[7] + 1;
        if (t->v[7] > 999) t->v[7] = 999;
        if (!(lim[28] > t->v[7]) && !t->y0) {
            GS8(0xd64 + 7) = 1;
        }
        if (GS8(0xd6e + 7) == 0) {
            found = 1;
            GS8(0xd6e + 7) = found;
        }
        changed = 1;
    }
    if (!found && t->v[8] < m[8]) {
        t->v[8] = t->v[8] + 1;
        if (t->v[8] > 999) t->v[8] = 999;
        if (!(lim[32] > t->v[8]) && !t->y1) {
            GS8(0xd64 + 8) = 1;
        }
        if (GS8(0xd6e + 8) == 0) {
            found = 1;
            GS8(0xd6e + 8) = found;
        }
        changed = 1;
    }
    if (!found && t->v[9] < m[9]) {
        t->v[9] = t->v[9] + 1;
        if (t->v[9] > 999) t->v[9] = 999;
        if (!(lim[36] > t->v[9]) && !t->y2) {
            GS8(0xd64 + 9) = 1;
        }
        if (GS8(0xd6e + 9) == 0) {
            found = 1;
            GS8(0xd6e + 9) = found;
        }
        changed = 1;
    }
            if (changed) {
                Auction_PlaySound(0x8007);
            } else {
                GS8(0xd60) = 1;
            }
        }
        {
        s32 z, i;
        i = 0;
        z = i;
        goto cond;
body:
        {
            u8 *g1 = gAuction.g;
            s8 *a6e = (s8 *)((s32)g1 + 0xd6e);
            s8 c = a6e[i];
            if (c != 0 && c < 8) {
                s8 *a78;
                *(s8 *)(g1 + 0xd60) = z;
                a78 = (s8 *)(gAuction.g + 0xd78);
                a78[i] = a78[i] + 1;
                if (*(s8 *)(gAuction.g + i + 0xd78) == 6) {
                    a6e = (s8 *)(gAuction.g + 0xd6e);
                    a6e[i] = a6e[i] + 1;
                    *(s8 *)(gAuction.g + i + 0xd78) = z;
                }
            }
        }
        i++;
cond:
        if (i < 10) goto body;
        }
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
