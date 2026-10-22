#include "types.h"

typedef struct {
    u32 pad0 : 8;
    u32 vis : 5;
    u32 win : 3;
    u32 rest : 16;
} DC;

typedef struct {
    u16 prio : 2;
    u16 pad : 4;
    u16 mos : 1;
    u16 rest : 9;
} BC;

#define DCA ((volatile DC *)0x04000000)
#define DCB ((volatile DC *)0x04001000)
#define BCA(n) ((volatile BC *)(0x04000008 + (n) * 2))
#define BCB(n) ((volatile BC *)(0x04001008 + (n) * 2))

extern void func_0201e21c(u32);
extern void func_0202107c(void);
extern void func_020045bc(void);
extern void func_02003cd4(u32);
extern void func_02003748(u32);
extern void func_020039d8(u32);
extern void func_02003eac(u32);
extern void func_020040e8(u32);
extern void func_02004190(u32);
extern void func_020040c8(u32);
extern void func_02003584(u32, u32, u32);
extern void func_020035ec(u32);
extern u32 func_0201f568(void);
extern void func_020a1b3c(u32);

void func_020210b4(u32 a)
{
    func_0201e21c(1);
    func_0202107c();
    switch (a) {
    case 0:
    case 1:
    case 2:
        func_020045bc();
        func_02003cd4(0xb);
        func_02003748(0x10);
        func_020039d8(0x20);
        func_02003eac(0x40);
        func_020040e8(4);
        func_02004190(0x100);
        func_020040c8(0x80);
        func_02003584(1, 5, 1);
        {
        volatile DC *d = DCA;
        volatile BC *b = BCA(0);
        d->vis = 0x1f;
        d->win = 0;
        b[0].prio = 2;
        b[0].mos = 0;
        b[1].prio = 3;
        b[1].mos = 0;
        b[2].prio = 0;
        b[2].mos = 0;
        b[3].prio = 1;
        b[3].mos = 0;
        }
        *(vu16 *)0x0400000a &= 0x43;
        func_020035ec(0);
        {
        volatile DC *d = DCB;
        volatile BC *b = BCB(0);
        d->vis = 0x1f;
        d->win = 0;
        b[0].prio = 3;
        b[0].mos = 0;
        b[1].prio = 2;
        b[1].mos = 0;
        b[2].prio = 1;
        b[2].mos = 0;
        b[3].prio = 0;
        b[3].mos = 0;
        }
        *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & 0xffcfffef) | 0x10;
        *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & 0xffcfffef) | 0x10;
        if (a == 2) {
            func_020a1b3c(4);
            break;
        }
        switch (func_0201f568()) {
        case 0:
        case 8:
            func_020a1b3c(0);
            break;
        case 1:
            break;
        case 2:
            func_020a1b3c(3);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_020a1b3c(2);
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        func_020045bc();
        func_02003cd4(0xb);
        func_02003748(0x10);
        func_020039d8(0x20);
        func_02003eac(0x40);
        func_020040e8(4);
        func_02004190(0x100);
        func_020040c8(0x80);
        func_02003584(1, 0, 1);
        {
        volatile DC *d = DCA;
        volatile BC *b = BCA(0);
        d->vis = 0x1f;
        d->win = 0;
        b[0].prio = 2;
        b[0].mos = 0;
        b[1].prio = 3;
        b[1].mos = 0;
        b[2].prio = 1;
        b[2].mos = 0;
        b[3].prio = 0;
        b[3].mos = 0;
        }
        *(vu16 *)0x0400000a &= 0x43;
        *(vu16 *)0x0400000c &= 0x43;
        *(vu16 *)0x0400000e &= 0x43;
        *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & 0xffcfffef) | 0x10;
        if (a == 3 || a == 8) {
            func_020a1b3c(2);
        } else if (a == 5) {
            func_020a1b3c(5);
        } else {
            func_020a1b3c(3);
        }
        return;
    }
}
