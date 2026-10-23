#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct N { struct N *next; u8 pad[0xf0]; u8 f4; } N;
typedef struct { u8 pad[0x25a0]; N *head; } S;
extern void func_02009594(void *, s32, s32);
extern void *func_0205d820(N *);
extern s32 func_020b4e18(void *, s32);
extern s32 func_020621f8(void *);
extern void func_0205d654(void *);
extern void func_0205cddc(S *, N *);
extern void func_02062f00(void *, s32, s32);
extern void func_0206e718(void *, s32);
extern void func_0206d858(void *, s32);
extern s32 func_020620c4(void *);
extern s32 func_020ad8fc(void *);
extern s32 func_02065f28(void *);
extern void func_02098bf8(void *);
extern void func_020ad82c(void *);
extern s32 func_020adbe4(void);
extern void func_020ad95c(void *, s32);
extern s32 func_020ad9e4(void);
extern void func_02047790(T *);
extern void func_020611b8(void *, s32, s32, s32, void *, s32, s32);
extern void func_020ad2dc(void *, s32, s32);
extern void func_0205d69c(void *);
extern void func_020baa44(void *);
extern void func_02062034(void);
static inline BOOL m(void *o, s32 k) { return (func_020b4e18(o, 8) & k) != 0; }
void func_02081b38(S *s, s32 flag, T *t)
{
    void *p[18];
    u8 c[0x12];
    u8 b[0x12];
    u8 a[0x12];
/*D0*/
    N *n;
    N *next;
    void *o;
    s32 i;
    s32 j;
/*D1*/
    func_02009594(c, 0, 0x12);
    func_02009594(b, 0, 0x12);
    func_02009594(a, 0, 0x12);
    n = s->head;
    i = 0;
    goto cond;
loop:
    next = n->next;
    o = func_0205d820(n);
    if (m(o, 0x20)) goto adv;
    if (func_020621f8(o) != 0 || (n->f4 & 1)) {
        func_0205d654(o);
        if (m(o, 0x400) && flag == 0) goto c7c;
        if (n->f4 & 1) {
            if (!m(o, 1)) a[i] = 1;
        }
        func_0205cddc(s, n);
        c[i] = func_020621f8(o);
        b[i] = 1;
        p[i] = o;
        i++;
        func_02062f00(o, 1, 1);
        goto adv;
c7c:
        func_0206e718(o, 1);
        func_0206d858(o, 0x1f);
        goto adv;
    }
    if (func_020620c4(o) != 0) goto adv;
    if (func_020ad8fc(o) != 0) goto adv;
    b[i] = c[i] = 0;
    p[i] = o;
    i++;
adv:
    n = next;
cond:
    if (n != 0) goto loop;
    {
    j = flag = 0;
    goto jc1;
jb1:
    if (func_02065f28(p[j]) != 0) {
        func_02098bf8(p[j]);
        func_020ad82c(p[j]);
        flag = 1;
    }
    j++;
jc1:
    if (j < i) goto jb1;
    }
    if (flag != 0 && func_020adbe4() != 0) {
        func_020ad95c((u8 *)s + 0x2400 + 0x1c8, 0x18);
        do {
            t->f0c(1);
        } while (func_020ad9e4() == 0);
    }
    func_02047790(t);
    func_020611b8((u8 *)s + 0x2400 + 0x1c8, 0, 0x18, 0, p, i, *(u16 *)((u8 *)s + 0x2600 + 0xae));
    if (func_020adbe4() != 0 && i != 0) {
        func_020ad2dc(p, i & 0xff, 1);
        do {
            t->f0c(1);
        } while (func_020adbe4() != 1);
    }
    {
    j = 0;
    goto jc2;
jb2:
    if (b[j] != 0) {
        if (c[j] == 0) {
            func_02062f00(p[j], 1, 0);
        }
        func_0205d69c(p[j]);
    }
    if (a[j] != 0) {
        func_020baa44(p[j]);
    }
    j++;
jc2:
    if (j < i) goto jb2;
    }
    func_02062034();
}
