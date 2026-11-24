#pragma opt_strength_reduction off
#include "types.h"

typedef struct E { u8 cnt; u8 name[0x43]; u32 h; } E;
typedef struct Buf { u8 b[0x40]; } Buf;
extern E data_02128a3c[4];
extern Buf gEfxAudioArchivePathTemplate;
extern void strcat(u8 *b, u8 *s);
extern s32 strcmp(u8 *a, u8 *b);
extern void SndPlayer_UnloadArchive(u32 h);
extern void EfxAudio_ClearArchiveRecord(E *e);

void EfxAudio_ReleaseArchive(u32 *out, u8 *name, u32 flag)
{
    Buf buf = gEfxAudioArchivePathTemplate;
    u8 i;
    E *e;
    strcat(buf.b, name);
    i = 0;
    goto test;
body:
    e = &data_02128a3c[i];
    if (strcmp(e->name, buf.b) == 0) {
        e->cnt = e->cnt - 1;
        if (flag == 0) {
            if (e->cnt != 0) return;
        }
        SndPlayer_UnloadArchive(e->h);
        EfxAudio_ClearArchiveRecord(e);
        *out = 0;
        return;
    }
    i = i + 1;
test:
    if (i < 4) goto body;
    if (flag != 0) {
        *out = 0;
    }
}
