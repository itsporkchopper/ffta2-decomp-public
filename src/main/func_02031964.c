#include "types.h"
typedef struct { u8 pad[0x4d]; u8 f4d; } C;
typedef struct { u8 type; u8 fl : 1; u16 cnt; u8 pad2[0x10 - 4]; C *c; } O;
extern void func_02033a34(O *o, s32 q);
extern void func_02032f64(O *o, s32 q);
extern void func_02031dbc(O *o, s32 q);
extern void func_02041130(O *o, s32 q);
extern void func_020e81bc(O *o, s32 q);
extern void func_020d29d0(O *o, s32 q);
extern void func_020d6b4c(O *o, s32 q);
extern void func_020d6f40(O *o, s32 q);
extern void func_020f0518(O *o, s32 q);
extern void func_020f9f84(O *o, s32 q);
void func_02031964(O *o, s32 q)
{
    if (o->c->f4d != 0) {
        o->cnt++;
        if (o->cnt >= o->c->f4d) {
            o->cnt -= o->c->f4d;
            o->fl = o->fl ^ 1;
            if (o->fl) return;
        }
    }
    switch (o->type) {
    case 2: func_02033a34(o, q); break;
    case 5: func_02032f64(o, q); break;
    case 0xa2: func_02031dbc(o, q); break;
    case 0xd: func_02041130(o, q); break;
    case 0xe: func_020e81bc(o, q); break;
    case 0xd2: break;
    case 0xd4: func_020d29d0(o, q); break;
    case 0xd5: func_020d6b4c(o, q); break;
    case 0xd6: func_020d6f40(o, q); break;
    case 0: case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: func_020f0518(o, q); break;
    case 0x10: func_020f9f84(o, q); break;
    }
}
