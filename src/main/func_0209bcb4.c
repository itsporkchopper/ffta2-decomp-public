#include "types.h"
typedef struct { u8 pad[0xc]; u8 b0c; u8 st; u8 pad2[2]; u32 f10; u16 h14; u8 b16; u8 b17; } O;
typedef struct { u8 pad[8]; O *o; } R;
typedef struct { u32 f0; u16 h4; u16 p6; u32 f8; u32 fc; u32 x[2]; } A;
extern struct { u32 f0, f4, f8, fc, f10, f14; } data_0212eff8;
extern s32 func_02084a98(u32 a);
extern void func_02084af8(s32 a, u32 b, s32 c);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_02084e74(u32 a, void *b);
extern u32 func_02054034(void *a, void *b);
extern s32 func_0205355c(u32 a);
extern void func_02084d38(u32 a);
extern void func_02099e94(void);
extern void func_020991a8(R *r);
extern void func_0201dcb8(R *r);
void func_0209bcb4(R *r)
{
    O *o = r->o;
    A a;
    u32 b[4];
    s32 v;
    if (o == 0) return;
    switch (o->st) {
    case 0:
        if (func_02084a98(o->f10) == 0) {
            func_02084af8(8, o->f10, 1);
            o->b0c = 1;
        }
        o->st = 1;
        return;
    case 1:
        if (func_02084a98(o->f10) != 2) return;
        func_02009594(&a, 0, 0x18);
        a.fc = 0;
        func_02009594(b, 0, 0x10);
        a.f0 = o->b16;
        a.f8 = o->b17 != 0;
        if (a.f0 <= 1) a.h4 = 0x12;
        func_02084e74(o->h14, b);
        *(u32 *)((u8 *)o + 8) = func_02054034(&a, b);
        o->st = 2;
        return;
    case 2:
        v = func_0205355c(*(u32 *)((u8 *)o + 8));
        switch (v) {
        case 6:
            if (o->b0c != 0) func_02084d38(o->f10);
            o->st = 3;
            break;
        case 7:
            break;
        }
        return;
    case 3:
        func_02099e94();
        func_020991a8(r);
        func_0201dcb8(r);
        data_0212eff8.fc = 0;
        break;
    }
}
