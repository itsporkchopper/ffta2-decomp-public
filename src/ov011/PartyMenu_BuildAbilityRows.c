#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 lo : 8;
    u32 mid : 8;
    u32 b16 : 1;
    u32 b17 : 1;
    u32 b18 : 1;
} Ent;

typedef struct {
    u16 h0;
    u16 h2;
    u8 b4;
    u8 pad5 : 4;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 pad6[2];
} Src;

typedef union {
    u32 w;
    struct {
        s32 lo : 8;
        u32 mid : 8;
        u32 pad16 : 8;
        u32 b24 : 1;
        u32 b25 : 1;
    } b;
} M;

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
} In;

typedef struct {
    u8 pad0[0x84];
    In *in;
    u8 pad88[0x208 - 0x88];
    u32 w208;
    u8 pad20c[0x218 - 0x20c];
    u8 *tab;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Unit_GetProperty(u8 *, s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern u16 Unit_BuildAbilityRows(s32, void *, u8 *, M *);
extern u32 Msg_GetString(u16, s32, s32);
extern u8 *Unit_GetAbilityProgressPointer(u8 *, u16, u16, u8, s32 *, s32, s32);
extern void Mem_Free(void *);

u16 PartyMenu_BuildAbilityRows(Self *self, u8 a, u16 *out1, s32 *out2) {
    M m;
    s32 loc;
    void *p;
    u16 x1c;
    u32 id;
    u8 *tab;
    Src *src;
    Ent *e;
    u8 *o;
    u16 i;
    u16 n;
    u8 *r;
    u16 h4;
    u16 h6;
    o = PartyMenu_GetSelectedEntry(self);
    id = 0;
    MI_CpuFill8(&m, id, 4);
    m.b.b24 = 0;
    m.b.b25 = 0;
    m.b.mid = 5;
    switch (self->w208 - 0x60) {
    default:
    case 0:
    case 1:
    case 2:
    case 5:
        m.b.lo = a;
        x1c = m.b.lo + 0x7d0;
        break;
    case 3:
        m.w |= 0x14000000;
        id = (u16)Unit_GetProperty(o, 0x28);
        x1c = id + 0xbb8;
        break;
    case 4:
        m.w |= 0x18000000;
        id = (u16)Unit_GetProperty(o, 0x29);
        x1c = id + 0xbb8;
        break;
    }
    p = Mem_AllocFromHeap(5, 0x200, 2, 1);
    n = Unit_BuildAbilityRows(0x3f, p, o, &m);
    tab = self->tab;
    e = (Ent *)(tab + 0x84);
    src = (Src *)p;
    MI_CpuFill8(e, 0, 0x300);
    if (self->in->h5ec == 0x10) {
        e->h4 = 0;
        e->h6 = 0;
        e->w0 = Msg_GetString(0x23d8, 0, 0);
        e->lo = 0;
        e->b17 = 1;
        e->b18 = 0;
        e++;
    }
    i = 0;
    goto cond;
body: {
        e->h4 = src->h0;
        e->h6 = src->h2;
        e->w0 = Msg_GetString(e->h4 + 0xbb8, 0, 0);
        h6 = e->h6;
        h4 = e->h4;
        r = Unit_GetAbilityProgressPointer(o, h4, h6, Unit_GetProperty(o, 6), &loc, 0, 1);
        e->lo = loc;
        e->b17 = src->f4;
        e->b18 = src->f5;
        if (r != 0) {
            s32 v = *r;
            if (v & 0x80) {
                e->b16 = 1;
                e->mid = 100;
            } else {
                e->mid = ((v & 0x7f) * 100) / loc;
            }
        }
        i++;
        src++;
        e++;
    }
cond:
    if (i < n) goto body;
    Mem_Free(p);
    if (out1 != 0) {
        *out1 = x1c;
    }
    if (self->in->h5ec == 0x10) {
        if (id != 0) {
            ((Ent *)(tab + 0x84))->b17 = 0;
            if (out2 != 0) {
                s32 j;
                *out2 = i = 0;
                goto c2;
            b2:
                j = i + 1;
                if (id == ((Ent *)(tab + 0x84))[j].h4) {
                    *out2 = j;
                    goto end;
                }
                i = j;
            c2:
                if (i < n) goto b2;
            }
        }
    end:
        n++;
    }
    return n;
}
#pragma opt_lifetimes reset
