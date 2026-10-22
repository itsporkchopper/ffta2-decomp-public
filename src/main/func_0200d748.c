#include "types.h"

typedef struct { u16 a, b; } Pt;

typedef struct {
    u32 x : 12;
    u32 y : 12;
    u32 t : 1;
    u32 v : 2;
} B;

typedef union {
    Pt p;
    B b;
} U;

typedef struct {
    u16 x, y, t, v;
} E;

typedef struct {
    u16 f0;
    u16 pad2;
    void (*cb)(u32, u32, u32);
    u16 f8, fa, fc, fe;
    u16 f10;
    u16 pad12;
    E *f14;
    u16 f18;
    u8 pad1a[0x1c];
    u16 f36, f38, f3a;
} T;

extern T data_021209d0;
extern void func_02008e98(void);

void func_0200d748(u32 tag, u32 data, u32 err)
{
    u16 d = data;
    u32 cmd = (u32)((d & 0x7f00) << 8) >> 16;
    u8 v;
    U u1;
    U u2;
    if (err != 0) {
        data_021209d0.f38 |= 1 << cmd;
        if (data_021209d0.cb != 0) {
            data_021209d0.cb(cmd, 4, 0);
        }
        return;
    }
    if (cmd == 0x10) {
        u16 i;
        E *e;
        u32 x, y, t, w;
        data_021209d0.f10++;
        if (data_021209d0.f10 >= data_021209d0.f18) {
            data_021209d0.f10 = 0;
        }
        u1.p = *(Pt *)0x27fffaa;
        i = data_021209d0.f10;
        e = data_021209d0.f14;
        x = u1.b.x;
        y = u1.b.y;
        t = u1.b.t;
        w = u1.b.v;
        e[i].x = x;
        e[i].y = y;
        e[i].t = (u8)t;
        e[i].v = (u8)w;
        if (data_021209d0.cb != 0) {
            data_021209d0.cb(cmd, 0, data_021209d0.f10 & 0xff);
        }
        return;
    }
    if (!(data & 0x1000000)) {
        return;
    }
    switch (d & 0xff) {
    case 0:
        switch (cmd) {
        case 0:
            u2.p = *(Pt *)0x27fffaa;
            data_021209d0.f8 = u2.b.x;
            data_021209d0.fa = u2.b.y;
            data_021209d0.fc = (u8)u2.b.t;
            data_021209d0.fe = (u8)u2.b.v;
            data_021209d0.f36 = 0;
            break;
        case 1:
            data_021209d0.f36 = 2;
            break;
        case 2:
            data_021209d0.f36 = 0;
            break;
        }
        data_021209d0.f3a &= ~(1 << cmd);
        if (data_021209d0.cb != 0) {
            data_021209d0.cb(cmd, 0, 0);
        }
        return;
    case 4:
        v = 3;
        break;
    case 2:
        v = 1;
        break;
    case 3:
        v = 2;
        break;
    default:
        goto def;
    }
    data_021209d0.f38 |= 1 << cmd;
    data_021209d0.f3a &= ~(1 << cmd);
    if (data_021209d0.cb != 0) {
        data_021209d0.cb(cmd, v, 0);
    }
    return;
def:
    func_02008e98();
}
