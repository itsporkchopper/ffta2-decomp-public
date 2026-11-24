#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

void SndPlayer_FadeVolume(S *s, s32 t, s32 v)
{
    s32 n = v * 127 / 100;
    s32 x;
    if (n > 0x7f) {
        n = 0x7f;
    }
    if (n < 0) {
        n = 0;
    }
    s->ab0 = t;
    x = n << 12;
    if (t == 0) {
        s->aa8 = x;
        return;
    }
    s->abc = t;
    s->ab4 = s->aa8;
    s->ab8 = x;
}
