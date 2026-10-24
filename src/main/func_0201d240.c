#include "types.h"

typedef struct S {
    u8 pad0[0xe8];
    u8 sub[0x28];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 w114;
    s32 w118;
    u32 w11c;
    s32 w120;
    u8 pad124[0x28];
    s32 *p14c;
    u32 w150;
    s32 w154;
    s32 w158;
    s32 w15c;
    u8 pad160[8];
    void (*fn168)(struct S *);
    u32 w16c;
    void (*fn170)(struct S *);
} S;


extern S data_0212544c[];
extern const s16 data_021189e8[];
extern void func_0201d37c(S *o);
extern void func_0201bc1c(S *o);
extern void func_0201bc8c(S *o, s32 v);
extern void func_0201d5ec(void *p);
extern s32 func_0201d5b8(void *p);
extern s32 func_0201d604(void *p);


void func_0201d240(void)
{
    const s16 *t;
    s32 i;
    s32 v;
    s32 idx;
    s32 w;
    S *o;
    o = data_0212544c;
    t = data_021189e8;
    for (i = 0; i < 4; i++, o++) {
        if (!o->f0) {
            continue;
        }
        if (o->w114 == 0) {
            func_0201d37c(o);
            continue;
        }
        if (o->f2 && o->w118 != 0) {
            func_0201bc1c(o);
            o->f1 = 1;
            o->f2 = 0;
        }
        if (!o->f1) {
            continue;
        }
        func_0201d5ec(o->sub);
        v = t[o->w154];
        idx = func_0201d5b8(o->sub) >> 8;
        w = t[idx];
        v = t[o->w158] + (w + v);
        if (v != o->w15c) {
            func_0201bc8c(o, v);
            o->w15c = v;
        }
        if (!o->f3) {
            continue;
        }
        if (func_0201d604(o->sub) != 0) {
            func_0201d37c(o);
        }
    }
}
