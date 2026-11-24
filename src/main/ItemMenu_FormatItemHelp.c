#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u16 h0;
    u8 pad2[2];
    u8 b4;
    u8 pad5[0xd];
    u8 b12;
    u8 pad13[0x11];
    u8 b24 : 1;
} Ent;

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u32 f18;
    u8 pad1c[0xb];
    u8 b27;
} Obj;

extern Ent *ItemData_GetRecord(u32 a);
extern u32 Msg_GetString(u32 a, u32 b, u32 *c);
extern void UiText_SetString(Obj *o, u32 h, u32 sz);
extern s32 func_0204aa60(u32 h);
extern u32 Text_GetNextSegment(u32 h);
extern void Text_Copy(u8 *d, u32 s);
extern void Text_Concat(u8 *d, u8 *s, u32 t);
extern BOOL func_02048a78(u32 id);

void ItemMenu_FormatItemHelp(u32 base, u32 incoming_h, u32 id, u8 *dst)
{
    u32 h;
    s32 ok;
    Ent *e = 0;
    s32 i;
    u32 x;
    Obj *b;
    Obj *a;
    u32 sz = 0;
    Obj *c;
    Obj *d;
    Obj *p;
    h = incoming_h;
    if (id != 0 && id < 0x19c) ok = 1; else ok = 0;
    if (ok != 0) e = ItemData_GetRecord(id);
    i = 0;
    goto initial_loop_test;
initial_loop_body:
    { Obj *t = ((Obj **)h)[i]; i++; t->b27 = 1; }
initial_loop_test:
    if (i < 4) goto initial_loop_body;
    a = ((Obj **)h)[0];
    b = ((Obj **)h)[1];
    c = ((Obj **)h)[2];
    d = ((Obj **)h)[3];
    p = a;
    if (id != 0 && e != 0 && e->b12 != 0) {
        p = b;
        b = d;
        d = a;
    }
    h = Msg_GetString((u16)(id + 0x9858), 0, &sz);
    p->f18 = base;
    UiText_SetString(p, h, sz);
    p->f8 |= 0x400000;
    if (h != 0) base += (u32)func_0204aa60(h) << 6;
    if (h != 0) h = Text_GetNextSegment(h);
    b->f18 = base;
    UiText_SetString(b, h, 0);
    b->f8 |= 0x400000;
    if (h != 0) base += (u32)func_0204aa60(h) << 6;
    if (h != 0) h = Text_GetNextSegment(h);
    d->f18 = base;
    UiText_SetString(d, h, 0);
    d->f8 |= 0x400000;
    if (id != 0 && e != 0) {
        x = Msg_GetString((u16)(e->h0 + 0x4662), 0, &sz);
        Text_Copy(dst, x);
        if (func_02048a78(id) != 0) {
            if (e->b24 == 1) {
                x = Msg_GetString(0x4661, 0, &sz);
                Text_Concat(dst, dst, x);
            } else {
                x = Msg_GetString(0x4660, 0, &sz);
                Text_Concat(dst, dst, x);
            }
        }
        if (e->b4 != 0) {
            x = Msg_GetString(0x465f, 0, &sz);
            Text_Concat(dst, dst, x);
            x = Msg_GetString((u16)(e->b4 + 0x46bc), 0, &sz);
            Text_Concat(dst, dst, x);
        }
        if (e->b12 != 0) {
            h = Msg_GetString((u16)(e->b12 + 0x46c4), 0, &sz);
            UiText_SetString(d, h, sz);
        }
        if (h != 0) base += (u32)func_0204aa60(h) << 6;
        c->f18 = base;
        UiText_SetString(c, dst, sz);
    } else {
        if (id >= 0x19c && id < 0x1af) ok = 1; else ok = 0;
        if (ok != 0) {
            if (h != 0) base += (u32)func_0204aa60(h) << 6;
            c->f18 = base;
            UiText_SetString(c, Msg_GetString(0x4686, 0, &sz), sz);
        } else {
            UiText_SetString(c, 0, 0);
        }
    }
    c->f8 |= 0x400000;
}
