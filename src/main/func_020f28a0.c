#pragma opt_common_subs off
#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
typedef struct {
    u8 f0;
    u8 n;
    u16 f2;
    u16 ids[8];
    s32 flag : 1;
    u32 f1 : 1;
    u32 pad : 30;
    u8 st;
} S;
typedef struct { u8 a; u8 p[2]; u8 f3 : 1; } C2;
typedef struct { u32 w; u32 x; } W;
typedef struct { u8 b; u8 p[7]; } B;
extern const W data_0211b214[5];
extern const B data_0211b218[];
extern F *func_020f21b8(u32 id);
extern C2 *func_020cb288(u32 id);
extern s32 func_020f25b4(u32 id, S *o, u16 *src);
extern s32 func_020f2478(u32 id, S *o);
extern s32 func_020f2288(F *p);
extern s32 func_020f2214(F *p);
extern s32 func_020f2330(F *p);
extern s32 func_020f513c(u32 id);

#define COUNT() (src != 0 ? func_020f25b4(id, &buf, src) : func_020f2478(id, &buf))

s32 func_020f28a0(u32 mask, s32 id, s32 flag, u16 *src)
{
    S buf;
    s32 found;
    F *q;
    s32 n;
    s32 i;
    s32 j;
    u32 m100;
    u32 m2000;
    u16 *ids;
    C2 *c;
    c = 0;
    q = func_020f21b8(id);
    if (src == 0) c = func_020cb288(id);
    if (flag == 0) {
        if (src != 0) {
            if (src[0] != 0 && id != src[0]) return 0;
        } else {
            if (c->a == 5) return 0;
        }
    }
    if (mask & 0x400) {
        if (q->lo == 5) return 1;
        n = COUNT();
        i = 0;
        ids = buf.ids;
        goto c1;
    b1:
        if (func_020f21b8(ids[i])->lo == 0xa) return 1;
        i++;
    c1:
        if (i < n) goto b1;
    }
    if (mask & 0x4000) {
        if (q->lo == 8) return 1;
        n = COUNT();
        if (buf.flag == 0) {
            i = 0;
            ids = buf.ids;
            goto c2;
        b2:
            if (func_020f21b8(ids[i])->lo == 8) return 1;
            i++;
        c2:
            if (i < n) goto b2;
        }
    }
    if (q->lo == 6) {
        if (mask & 0x800) {
            if (func_020f2288(q) != 0) return 1;
        }
        if (mask & 0x1000) {
            if (func_020f2288(q) == 0) return 1;
        }
    }
    if (q->lo == 8) {
        if (mask & 0x8000) {
            if (func_020f2288(q) != 0) return 1;
        }
        if (mask & 0x10000) {
            if (func_020f2288(q) == 0) return 1;
        }
    }
    if (src != 0) {
        if (((u8 *)src)[0x21] & 2) return 0;
    } else {
        if (c->a == 3) {
            if (mask & 0x40000000) {
                if (c->f3 != 0) {
                    if (func_020f513c(id) != 0) return 1;
                }
            }
            return 0;
        }
    }
    if (mask & 0x40000000) {
        if (func_020f2214(q) != 0) return 1;
    }
    if (mask & 0x10000000) {
        if (func_020f2214(q) != 0) return 1;
    }
    if (mask & 0x20000000) {
        if (func_020f513c(id) != 0) return 1;
    }
    if (mask & 0x2100) {
        n = COUNT();
        id = found = 0;
        ids = buf.ids;
        goto c3;
    b3:
        if (func_020f2330(func_020f21b8(ids[id])) != 0) {
            found = 1;
            goto e3;
        }
        id++;
    c3:
        if (id < n) goto b3;
    e3:
        ids = buf.ids;
        j = 0;
        m100 = mask & 0x100;
        m2000 = mask & 0x2000;
        goto c4;
    b4:
        {
            F *t = func_020f21b8(ids[j]);
            if (found == 0 && m100 != 0) {
                if (t->lo == 3) return 1;
            }
            if (m2000 != 0 && found != 0) return 1;
        }
        j++;
    c4:
        if (j < n) goto b4;
    }
    id = 0;
    goto c5;
b5:
    if (mask & data_0211b214[id].w) {
        if (data_0211b218[id].b == q->lo) return 1;
    }
    id++;
c5:
    if (id < sizeof(data_0211b214) / sizeof(data_0211b214[0])) goto b5;
    if (mask & 0x40) {
        if (q->lo == 1 || q->lo == 2) {
            if (src != 0) {
                if (((u8 *)src)[0x21] & 4) return 1;
            } else {
                if (c->a == 4) return 1;
            }
        }
    }
    return 0;
}
