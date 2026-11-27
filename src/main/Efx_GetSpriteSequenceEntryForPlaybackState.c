#include "types.h"

typedef struct { u8 pad[8]; u8 a8, a9; u8 pada[2]; s16 c; u8 pade[2]; } E;
typedef struct {
    u8 pad[0x10];
    u16 n10, n12, n14;
    u16 fl : 1;
    E *p18;
} N;

E *Efx_GetSpriteSequenceEntryForPlaybackState(N *n, u8 *st) {
    s32 last;
    s32 i;
    s32 sum;
    s32 lim;
    i = st[0];
    lim = st[1];
    last = st[2];
again:
    sum = 0;
    goto cond;
body:
    {
        E *e = &n->p18[i];
        switch (e->a8) {
        case 0: {
            s32 t = sum + e->a9;
            if (t > lim) {
                st[0] = i;
                st[1] = lim - sum;
                st[2] = last;
                return e;
            }
            sum = t;
            last = i;
            break;
        }
        case 1:
            if (i == e->c) {
                st[0] = i;
                st[2] = last;
                return &n->p18[last];
            }
            i = e->c - 1;
            break;
        case 2:
            switch (st[3]) {
            case 0:
                st[0] = i;
                st[2] = last;
                return &n->p18[last];
            case 1:
                lim -= sum;
                i = 0;
                goto again;
            case 2:
                return 0;
            }
            break;
        }
    }
    i++;
cond:
    if (i < ((volatile N *)n)->n10) goto body;
    switch (st[3]) {
    case 0:
        st[0] = i;
        st[2] = last;
        return &n->p18[last];
    case 1:
        lim -= sum;
        i = 0;
        goto again;
    case 2:
        return 0;
    default:
        return 0;
    }
}

