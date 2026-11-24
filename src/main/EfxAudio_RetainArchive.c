#pragma opt_strength_reduction off
#include "types.h"

typedef struct E { u8 cnt; u8 name[0x43]; u32 h; } E;
extern E data_02128a3c[4];
extern u8 data_0211bf84[];
extern s32 strcmp(u8 *a, u8 *b);
extern void strcpy(u8 *a, u8 *b);
extern u32 SndPlayer_LoadArchiveAuto(u8 *s);

#pragma opt_lifetimes off
void EfxAudio_RetainArchive(u32 *out, u8 *s, u32 flag)
{
    u8 i = 0;
    E *e;
    E *e2;
    u32 h;
    goto t1;
b1:
    e = &data_02128a3c[i];
    if (strcmp(e->name, s) == 0) {
        e->cnt = e->cnt + 1;
        *out = e->h;
        return;
    }
    i = i + 1;
t1:
    if (i < 4) goto b1;
    i = 0;
    goto t2;
b2:
    e2 = &data_02128a3c[i];
    if (strcmp(e2->name, data_0211bf84) == 0) {
        e2->cnt = 1;
        strcpy(e2->name, s);
        if (flag != 0) {
            h = 0;
        } else {
            h = SndPlayer_LoadArchiveAuto(s);
        }
        e2->h = h;
        *out = ((volatile E *)e2)->h;
        return;
    }
    i = i + 1;
t2:
    if (i < 4) goto b2;
    i = 0;
    goto t3;
b3:
    i = i + 1;
t3:
    if (i < 4) goto b3;
}
