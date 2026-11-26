#include "types.h"

typedef struct {
    u8 pad[0x990];
    s16 h990;
    s16 cur;
    s16 h994;
    s16 h996;
} Bank;

typedef struct {
    s8 bank;
    u8 pad[7];
    Bank banks[8];
} St;

typedef struct { u8 pad[0x7c]; u8 *sub; u8 pad2[0x218 - 0x80]; St *st; } Obj;

s32 PartyMenu_SelectBank(Obj *o, s32 idx)
{
    St *st = o->st;
    s32 cur = st->bank;
    Bank *b;
    Bank *b2;
    u8 *s;
    s32 v;
    if (idx != cur) {
    b = &st->banks[cur];
    s = o->sub;
    if (s == 0) {
        v = 0;
    } else {
        v = *(s16 *)(s + 0x9e) * *(s16 *)(s + 0xa6)
            + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
    }
    b->h994 = v;
    s = o->sub;
    if (s == 0) {
        v = 0;
    } else {
        v = *(s16 *)(s + 0x9e) * (*(s16 *)(s + 0xa6) + *(s16 *)(s + 0xa4))
            + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
    }
        b->h996 = v;
    b2 = &st->banks[idx];
    b2->cur = 0;
    b2->cur = 0;
    st->bank = idx;
    return 1;
    }
    return 0;
}
