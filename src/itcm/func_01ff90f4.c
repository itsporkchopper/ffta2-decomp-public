#include "types.h"

typedef struct {
    s8 kind;
    u8 pad[3];
    union {
        s32 w;
        struct { s16 idx; s16 mode; } h;
    } u;
} Ins;

typedef struct {
    Ins stack[0x40];
    s16 pad0;
    s16 base;
    u8 pad1[0x12];
    s16 sp;
    u8 pad2[0xb0];
    s32 *glob;
    s32 **loc;
} Ctx;

extern void ScriptVm_PopOperand(Ins *, Ctx *);
extern s32 ScriptVm_DecodeOperand(Ctx *, s32 *, Ins *);
extern s32 _fflt(s32);
extern s32 _ffix(s32);

void func_01ff90f4(s32 unused, Ins *in, Ins *tmp, Ctx *c) {
    s32 v;
    s32 m;
    s32 *dst;
    s32 w;
    Ins *o;
    ScriptVm_PopOperand(tmp, c);
    ScriptVm_PopOperand(in, c);
    m = ScriptVm_DecodeOperand(c, &v, tmp);
    o = &c->stack[c->sp++];
    switch (in->kind) {
    case 2:
        dst = (s32 *)&c->loc[c->base + in->u.h.idx];
        break;
    case 3:
        dst = (s32 *)&c->glob[in->u.h.idx];
        break;
    case 4:
        dst = c->loc[c->base + in->u.h.idx];
        break;
    case 5:
        dst = (s32 *)c->glob[in->u.h.idx];
        break;
    }
    if (in->u.h.mode != 2) {
        if (m != 2) {
            w = v;
        } else {
            *dst = v;
            w = _ffix(v);
        }
        *dst = w;
        o->kind = 0;
    } else {
        if (m != 1) {
            w = v;
        } else {
            w = _fflt(v);
        }
        *dst = w;
        o->kind = 1;
    }
    o->u.w = *dst;
}
