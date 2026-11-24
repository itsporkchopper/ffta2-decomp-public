#include "types.h"
typedef struct E {
    struct E *next;
    u32 f4;
    u32 f8;
    struct E *fc;
    u32 f10;
    u8 p14[0x10];
    s16 h24;
    s16 h26[4];
    u8 p2e[0x10];
    u8 f3e;
    u8 p3f;
    s16 h40;
    u8 p42[2];
    u16 h44;
    u8 p46[2];
    void *f48;
    void *f4c;
    u8 p50[4];
} E;
typedef struct { u8 p[0x150]; E *f150; } Q;
typedef struct { u8 p[0x10]; Q *f10; } Y;
typedef struct {
    u8 p0[0x1c];
    E e0;
    u8 p70[0x8];
} XD;
typedef struct {
    u8 p0[0x1c];
    u8 p1c[0x24];
    s16 h40;
    s16 h42[4];
    u8 p4a[0x1e];
    void *f68;
    u8 p6c[8];
    Y *f74;
} X;
typedef struct {
    u8 p0[0x10];
    X *f10;
    s16 h14;
    u8 p16[2];
    u16 h18;
    u8 p1a[2];
    E e[1];
} O;
extern s32 _s32_div_f(s32 a, s32 b);
extern E *List_Remove(E *list, E *e);
extern E *List_Prepend(E *list, E *e);
extern s32 List_Count(E *list);
extern E *UnitActorAfterimage_AcquireInstance(O *o);
extern void *func_ov000_01ffcf68(void);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void UnitActorAfterimage_Update(O *o)
{
    Q *q;
    E *p;
    E *nx;
    s32 dec;
    s32 i;
    s32 life;

    dec = _s32_div_f(0x1f, o->h14);
    if (dec == 0) {
        dec = 1;
    }
    q = o->f10->f74->f10;
    p = q->f150;
    goto c0;
b0:
    nx = p->next;
    if (p == (E *)((u8 *)o->f10 + 0x1c)) goto n0;
    i = 0;
    goto c1;
b1:
    if (p == &o->e[i]) {
        life = p->f3e - dec;
        if (life < 0) {
            life = 0;
        }
        p->f3e = life;
        if (p->f3e == 0) {
            p->fc = 0;
            q->f150 = List_Remove(q->f150, p);
        }
        goto n0;
    }
    i++;
c1:
    if (i < ((volatile O *)o)->h14) goto b1;
n0:
    p = nx;
c0:
    if (p != 0) goto b0;
    p = UnitActorAfterimage_AcquireInstance(o);
    *p = *(E *)((u8 *)o->f10 + 0x1c);
    p->fc = p;
    p->f8 = 0;
    p->f10 |= 0x1000000;
    p->next = 0;
    p->f4 = 0;
    p->h44 = o->h18;
    p->h40 = -(List_Count(q->f150) + 1);
    p->f4c = o->f10->f68;
    life = p->f3e - dec;
    if (life < 0) {
        life = 0;
    }
    p->f3e = life;
    q->f150 = List_Prepend(q->f150, p);
    p = q->f150;
    goto c2;
b2:
    nx = p->next;
    if (p == (E *)((u8 *)o->f10 + 0x1c)) goto n2;
    p->f48 = func_ov000_01ffcf68();
    p->h24 = o->f10->h40 - 1;
    i = 0;
    goto c3;
b3:
    p->h26[i] = o->f10->h42[i] - 6;
    i++;
c3:
    if ((u32)i < 4) goto b3;
n2:
    p = nx;
c2:
    if (p != 0) goto b2;
}
