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
    u8 pad0[0x202];
    s16 base;
    u8 pad1[0xc4];
    s32 *glob;
    s32 **loc;
} Ctx;

s32 ScriptVm_DecodeOperand(Ctx *c, s32 *out, Ins *in) {
    switch (in->kind) {
    case 0:
        *out = in->u.w;
        return 1;
    case 1:
        *out = in->u.w;
        return 2;
    case 2:
        *out = c->loc[c->base + in->u.h.idx];
        return in->u.h.mode;
    case 3:
        *out = c->glob[in->u.h.idx];
        return in->u.h.mode;
    case 4:
        *out = *c->loc[c->base + in->u.h.idx];
        switch (in->u.h.mode) {
        case 3:
            return 1;
        case 4:
            return 2;
        }
        return in->u.h.mode;
    case 5:
        *out = *(s32 *)c->glob[in->u.h.idx];
        switch (in->u.h.mode) {
        case 3:
            return 1;
        case 4:
            return 2;
        }
        return in->u.h.mode;
    case 0x36:
        *out = in->u.w;
        return 3;
    case 0x37:
        *out = in->u.w;
        return 4;
    default:
        return 0;
    }
}
