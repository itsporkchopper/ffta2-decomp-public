#include "types.h"

typedef struct It {
    u8 b0;
    u8 b1;
    u16 w2;
    u16 w4;
    u16 w6;
    void *p8;
} It;
typedef struct S {
    u8 n;
    u8 cur;
    u8 pad[0x402];
    It e[1];
} S;
typedef struct Ent {
    u16 w0;
    u16 w2;
    u16 w4;
    u16 w6;
} Ent;
typedef struct A {
    u8 pad0[0x84];
    u8 mode;
    u8 pad1[5];
    u16 f8a;
    u16 f8c;
    u16 f8e;
    Ent ent[1];
    u8 pad2[0xa8 - 0x98];
    S *s;
} A;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuWidget_ApplyListSelectionState(A *a)
{
    s32 i;
    s32 j;
    u16 k;
    S *s;
    S *post_s;
    It *it;
    Ent *en;
    a->s->cur = a->f8c;
    if (a->s->cur >= a->s->n) {
        a->s->cur = a->s->n - 1;
    }
    i = 0;
    goto c1;
b1:
    if (a->f8a == s->e[i].b0) {
        s->cur = i;
        goto d1;
    }
    i++;
c1:
    s = a->s;
    if (i < s->n) goto b1;
d1:
    i = 0;
    goto c2;
b2:
    it = &post_s->e[i];
    j = 0;
    goto c3;
b3:
    en = &a->ent[j];
    if (it->b0 == en->w0) {
        it->w4 = en->w2;
        it->b1 = en->w6;
        it->w6 = en->w2 + en->w6;
        if (it->w6 >= it->w2) {
            it->w6 = it->w2 - 1;
        }
        if (en->w4 != 0) {
            k = 0;
            goto c4;
b4:
            {
                u32 v = 0;
                switch (a->mode) {
                case 0:
                case 4:
                case 5:
                    v = ((u8 *)it->p8)[k];
                    break;
                case 1:
                case 2:
                case 3:
                    v = ((u16 *)it->p8)[k];
                    break;
                }
                if (v == en->w4) {
                    it->w6 = k;
                    it->b1 = 0xff;
                    goto d4;
                }
            }
            k++;
c4:
            if (k < it->w2) goto b4;
d4:;
        }
    }
    j++;
c3:
    if (j < a->f8e) goto b3;
    i++;
c2:
    post_s = a->s;
    if (i < post_s->n) goto b2;
}
