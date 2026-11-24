#include "types.h"
typedef struct { u8 t; u8 p1, p2, p3; u32 v; } E;
typedef struct { u32 a, b; } W;
typedef struct {
    E st[64];
    s16 sp, sp2;
    s32 ra, rb, rc;
    s32 pc;
    s16 save, dep;
    u8 pad218[4];
    s32 (*cb)(void *, u32);
    u8 pad220[0xa4];
    u8 *code;
    s32 *f2c8;
    s32 *stk;
} S;
typedef struct { s8 op; u8 len; s16 h2; s16 h4; s16 h6; } I;
extern void ScriptOp_Add(void);
extern void ScriptOp_Sub(void);
extern void ScriptOp_Mul(void);
extern void ScriptOp_Div(void);
extern void ScriptOp_BitOr(void);
extern void ScriptOp_BitAnd(void);
extern void ScriptOp_BitXor(void);
extern void ScriptOp_Shl(void);
extern void ScriptOp_Shr(void);
extern void ScriptVm_ApplyPower(void);
extern void ScriptVm_ApplyModulo(void);
extern void ScriptOp_Eq(void);
extern void ScriptOp_Ge(void);
extern void ScriptOp_Gt(void);
extern void ScriptOp_Le(void);
extern void ScriptOp_Lt(void);
extern void ScriptOp_Ne(void);
extern void ScriptOp_LogicalAnd(void);
extern void ScriptOp_LogicalOr(void);
extern void ScriptVm_PopOperand(void *, S *);
extern void ScriptVm_ApplyBinaryOp(S *, void *, void *, void *);
extern void ScriptVm_ApplyLogicalNot(u8 **, void *, S *);
extern void func_01ff90f4(u8 **, void *, void *, S *);
extern s32 ScriptVm_DecodeOperand(S *, s32 *, void *);
extern s32 _ffix(s32);
extern s32 _fflt(s32);
extern void MI_CpuCopy8(void *, void *, u32);

#define BIN(f) \
    ScriptVm_PopOperand(&A, o); \
    ScriptVm_PopOperand(&B, o); \
    ScriptVm_ApplyBinaryOp(o, &B, &A, (void *)f); \
    break;

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 func_0203aab4(S *o) {
    u8 *p;
    s32 v;
    W B;
    W A;
    volatile u16 t;
    s32 r;
    E *e;
    u8 *b;
    s32 pc;

top:
    b = o->code;
    pc = o->pc;
    p = b + pc;
    switch (*(s8 *)p) {
    case -1:
        break;
    case 0: case 1: case 2: case 3: case 4: case 5:
        o->st[o->dep++] = *(E *)p;
        break;
    case 6:
        BIN(ScriptOp_Add)
    case 7:
        BIN(ScriptOp_Sub)
    case 8:
        BIN(ScriptOp_Mul)
    case 9:
        BIN(ScriptOp_Div)
    case 10:
        BIN(ScriptOp_BitOr)
    case 11:
        BIN(ScriptOp_BitAnd)
    case 12:
        BIN(ScriptOp_BitXor)
    case 13:
        BIN(ScriptOp_Shl)
    case 14:
        BIN(ScriptOp_Shr)
    case 15:
        BIN(ScriptVm_ApplyPower)
    case 16:
        BIN(ScriptVm_ApplyModulo)
    case 17:
        BIN(ScriptOp_Eq)
    case 18:
        BIN(ScriptOp_Ge)
    case 19:
        BIN(ScriptOp_Gt)
    case 20:
        BIN(ScriptOp_Le)
    case 21:
        BIN(ScriptOp_Lt)
    case 22:
        BIN(ScriptOp_Ne)
    case 23:
        ScriptVm_ApplyLogicalNot(&p, &B, o);
        break;
    case 24:
        BIN(ScriptOp_LogicalAnd)
    case 25:
        BIN(ScriptOp_LogicalOr)
    case 26:
        func_01ff90f4(&p, &B, &A, o);
        break;
    case 27:
        o->dep = 0;
        break;
    case 28:
        o->sp += ((I *)p)->h2;
        break;
    case 29:
        o->sp2 = o->sp;
        break;
    case 30:
        o->sp = o->sp2;
        break;
    case 31:
        ScriptVm_PopOperand(&B, o);
        ScriptVm_DecodeOperand(o, &v, &B);
        o->dep = 0;
        if (v != 0) break;
        o->pc += ((I *)p)->h2;
        goto top;
    case 32:
        ScriptVm_PopOperand(&B, o);
        ScriptVm_DecodeOperand(o, &v, &B);
        o->dep = 0;
        if (v == 0) break;
        o->pc += ((I *)p)->h2;
        goto top;
    case 33:
        o->dep = 0;
        o->pc += ((I *)p)->h2;
        goto top;
    case 34: {
        ScriptVm_PopOperand(&B, o);
        ScriptVm_DecodeOperand(o, &v, &B);
        {
            s32 key = v;
            u8 *q = p;
            s32 j = 0;
            for (;;) {
                if (j >= ((volatile I *)q)->h2) break;
                if (key == *(s32 *)(q + 4 + j * 8)) {
                    o->pc += *(s32 *)(q + 8 + j * 8);
                    goto top;
                }
                j++;
            }
        }
        break;
    }
    case 35:
        ScriptVm_PopOperand(&B, o);
        r = ScriptVm_DecodeOperand(o, &v, &B);
        if (r == 1) {
            o->ra = v;
        } else {
            o->ra = _ffix(v);
        }
        break;
    case 36:
        o->ra--;
        o->dep = 0;
        if (o->ra == 0) break;
        o->pc += ((I *)p)->h2;
        goto top;
    case 37:
        o->stk[o->sp++] = o->ra;
        break;
    case 38:
        o->sp--;
        o->ra = o->stk[o->sp];
        break;
    case 39: {
        u32 n = o->dep << 3;
        MI_CpuCopy8(o, &o->stk[o->sp], n);
        o->sp += n >> 2;
        o->stk[o->sp++] = o->sp2;
        o->stk[o->sp++] = o->dep;
        break;
    }
    case 40: {
        s16 k;
        k = o->sp - 1;
        o->sp = k;
        o->dep = o->stk[k];
        k = o->sp - 1;
        o->sp = k;
        o->sp2 = o->stk[k];
        o->sp = o->sp - ((u32)(o->dep << 3) >> 2);
        MI_CpuCopy8(&o->stk[o->sp], o, o->dep << 3);
        break;
    }
    case 41:
        ScriptVm_PopOperand(&B, o);
        r = ScriptVm_DecodeOperand(o, &v, &B);
        if (r == 1) {
            o->rb = v;
        } else {
            o->rb = _ffix(v);
        }
        break;
    case 42:
        ScriptVm_PopOperand(&B, o);
        r = ScriptVm_DecodeOperand(o, &v, &B);
        if (r != 1) {
            o->rc = v;
        } else {
            o->rc = _fflt(v);
        }
        break;
    case 43:
        e = &o->st[o->dep++];
        e->t = 0;
        e->v = o->rb;
        break;
    case 44:
        e = &o->st[o->dep++];
        e->t = 1;
        e->v = o->rc;
        break;
    case 45: {
        s32 k;
        o->sp--;
        k = o->stk[o->sp];
        if (k == 0) return o->rb;
        o->pc = k;
        p = o->code + k;
        break;
    }
    case 46:
        ScriptVm_PopOperand(&B, o);
        r = ScriptVm_DecodeOperand(o, &v, &B);
        e = &o->st[o->dep++];
        e->t = 0;
        if (r == 1) {
            e->v = v;
        } else {
            e->v = _ffix(v);
        }
        break;
    case 47:
        ScriptVm_PopOperand(&B, o);
        r = ScriptVm_DecodeOperand(o, &v, &B);
        e = &o->st[o->dep++];
        e->t = 0;
        if (r == 2) {
            e->v = v;
        } else {
            e->v = _fflt(v);
        }
        break;
    case 48:
        o->stk[o->sp++] = o->pc;
        o->pc += *(s32 *)(p + 4);
        goto top;
    case 49: {
        if (o->cb == 0) break;
        t = ((I *)p)->h2;
        r = o->cb(o, t);
        if (r == 1) {
            s32 len;
            if (((I *)p)->op != 0x22) {
                len = ((I *)p)->len;
            } else {
                len = (((I *)p)->h2 - 1) * 8 + 12;
            }
            o->pc += len;
            return 1;
        }
        if (r != 0 && r != 3) break;
        return r;
    }
    case 50:
        ScriptVm_PopOperand(&B, o);
        ScriptVm_DecodeOperand(o, &v, &B);
        o->stk[o->sp + ((I *)p)->h2] = v;
        break;
    case 51:
        r = (s32)&o->stk[o->sp2 + ((I *)p)->h4];
        e = &o->st[o->dep++];
        e->v = r;
        switch (((I *)p)->h6) {
        case 1: case 3: case 4:
            e->t = 0x36;
            break;
        case 2:
            e->t = 0x37;
            break;
        }
        break;
    case 52:
        r = (s32)&o->f2c8[((I *)p)->h4];
        e = &o->st[o->dep++];
        e->v = r;
        switch (((I *)p)->h6) {
        case 1: case 3: case 4:
            e->t = 0x36;
            break;
        case 2:
            e->t = 0x37;
            break;
        }
        break;
    case 53:
        e = &o->st[o->dep++];
        e->t = 0;
        e->v = (u32)(p + 2);
        break;
    default:
        break;
    }
    {
        s32 len;
        if (((I *)p)->op != 0x22) {
            len = ((I *)p)->len;
        } else {
            len = (((I *)p)->h2 - 1) * 8 + 12;
        }
        o->pc += len;
    }
    goto top;
}
