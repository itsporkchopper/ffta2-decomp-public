#include "types.h"

typedef struct { u8 pad[8]; u8 a8, a9; u8 pada[2]; s16 c; u8 pade[2]; } E;
typedef struct {
    u8 pad[0x10];
    u16 n10, n12, n14;
    u16 fl : 1;
    E *p18;
} N;

E *Efx_GetSpriteSequenceEntryAtTime(N *n, s32 lim, s32 mode) {
    E *last = 0;
    s32 i;
    s32 sum;
again:
    sum = 0;
    i = 0;
    goto cond;
body:
    {
        E *e = &n->p18[i];
        switch (e->a8) {
        case 0:
            sum += e->a9;
            if (sum > lim) return e;
            last = e;
            break;
        case 1:
            if (i == e->c) return last;
            i = e->c - 1;
            break;
        case 2:
            switch (mode) {
            case 0: return last;
            case 1: lim -= sum; goto again;
            case 2: return 0;
            }
            break;
        }
    }
    i++;
cond:
    if (i < ((volatile N *)n)->n10) goto body;
    switch (mode) {
    case 0: return last;
    case 1: lim -= sum; goto again;
    case 2: return 0;
    default: return 0;
    }
}
