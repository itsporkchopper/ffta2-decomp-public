#include "types.h"

typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0x34]; u8 b34; u8 pad2[3]; s32 f38; } Q;
typedef struct Node { struct Node *next; } Node;
typedef struct {
    T *f0;
    u8 pad4[4];
    Q *f8;
    u8 pad[0x110];
    Node *f11c;
    s32 f120;
    s32 f124;
} S;
typedef struct { u8 pad[0x2d0]; S *f2d0; s32 f2d4; } O;

extern s32 data_02131634;
extern const char data_0211dee0[];
extern O *func_020da5ec(T *, s32);
extern void func_02013fd8(char *, s32);
extern void func_0203a800(O *);
extern void func_0201f188(void);
extern s32 func_0201fe38(char *);
extern s32 func_0201fea0(void);
extern s32 func_020427d8(void);
extern void func_0201ff60(s32, s32, s32);
extern s32 func_02020000(s32);
extern void func_0201ffe8(s32);
extern O *func_0203a7b8(s32, s32, void *);
extern s32 func_0207b9b8(Q *);
extern void func_0203a97c(O *, const char *, s32, s32, s32);
extern s32 func_0203b6cc(O *);
extern Node *func_020415ec(Node *, Node *);
extern void func_020d78c0(Node *);
extern void func_020d7330(void);
extern void func_0201dcb8(void);
extern void func_020da5b8(void);

void func_020da6a4(S *self, s32 b, O *o, Node *flag)
{
    char buf[0x80];
    s32 st, m;
        Q *q;

    data_02131634 = 0;
    if (o == 0) {
        o = func_020da5ec(self->f0, b);
    }
    o->f2d0 = self;
    st = 2;
top:
    if (st == 3) {
        func_02013fd8(buf, o->f2d4);
        func_0203a800(o);
        func_0201f188();
        o = (O *)func_0201fe38(buf);
        st = func_0201fea0();
        m = func_020427d8();
        func_0201ff60((s32)o, m, st);
        st = 1;
w2:
        if (func_02020000((s32)o) == 0) {
            self->f0->f0c(st);
            goto w2;
        }
        func_0201ffe8((s32)o);
        o = func_0203a7b8(m, 0x800, func_020da5b8);
        o->f2d0 = self;
        st = 2;
    }
    if (flag == 0 && st == 2) {
        q = self->f8;
        func_0203a97c(o, data_0211dee0, q->f38, q->b34, func_0207b9b8(q));
    }
    st = func_0203b6cc(o);
    if (st != 0) {
        self->f0->f0c(1);
        goto top;
    }
    if (self->f124 != 0) {
        func_0201f188();
    }
    flag = self->f11c;
    goto cond;
body:
    st = (s32)flag->next;
    self->f11c = func_020415ec(self->f11c, flag);
    func_020d78c0(flag);
    flag = (Node *)st;
cond:
    if (flag != 0) goto body;
    if (self->f120 != 0) {
        func_020d7330();
    }
    if (data_02131634 != 0) {
        func_0201dcb8();
    }
    func_0203a800(o);
    func_0201f188();
}
