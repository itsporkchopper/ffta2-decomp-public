#include "types.h"
typedef struct {
    u8 p0[0x10]; u16 h10, h12, h14, h16, h18, h1a, h1c, h1e;
    u32 f20, f24, f28, f2c; u8 p1[0x170-0x30];
    u32 f170, f174, f178, f17c, f180, f184, f188;
    s32 a : 1; s32 b : 1; s32 c : 1; s32 d : 1;
} Out;
extern void func_02030454();
void func_02034d14(Out *o) {
    if (!o->d) {
        if (o->f20) func_02030454(o->f20);
        if (o->f24) func_02030454(o->f24);
        if (o->f28) func_02030454(o->f28);
        if (o->f2c) func_02030454(o->f2c);
        if (o->f170) func_02030454(o->f170);
        if (o->f174) func_02030454(o->f174);
        if (o->f178) func_02030454(o->f178);
        if (o->f17c) func_02030454(o->f17c);
        if (o->f180) func_02030454(o->f180);
        if (o->f188) func_02030454(o->f188);
    }
    if (o->f184) func_02030454(o->f184);
    o->h10 = 0; o->h12 = 0; o->h14 = 0; o->h16 = 0;
    o->h18 = 0; o->h1a = 0; o->h1c = 0; o->h1e = 0;
    o->f20 = 0; o->f24 = 0; o->f28 = 0; o->f2c = 0;
    o->f170 = 0; o->f174 = 0; o->f178 = 0; o->f17c = 0;
    o->f180 = 0; o->f184 = 0; o->f188 = 0;
    o->a = 0; o->b = 0; o->c = 0; o->d = 0;
}
