#include "types.h"
#pragma opt_loop_invariants off

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 c[4];
    u8 f1c;
    u8 pad[3];
    u32 f20;
    u8 rest[0x54 - 0x24];
} S;

extern struct { u8 pad[0x44]; s32 f44; u32 f48; } gMenuGraphicsCharacterStagingBufferReserved;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Graphics_DrawQuadWithVertexColors(S *s);

#pragma opt_strength_reduction off
void Graphics_DrawFullscreenOverlay(void)
{
    S s;
    s32 i;
    u32 c;
    u16 t;
    u32 z;
    u32 d;
    u32 v4;

    if (gMenuGraphicsCharacterStagingBufferReserved.f44 == 0) {
        return;
    }
    MI_CpuFill8(&s, 0, 0x54);
    c = 0x7fff;
    s.c[3] = c;
    t = ((volatile S *)&s)->c[3];
    v4 = *(volatile u32 *)&gMenuGraphicsCharacterStagingBufferReserved.f48;
    i = 0;
    s.c[2] = t;
    s.c[1] = t;
    s.c[0] = t;
    s.f20 = 0;
    s.f4 = v4;
    s.fc = 0x100000;
    s.f10 = 0xc0000;
    switch (gMenuGraphicsCharacterStagingBufferReserved.f44) {
    default:
        d = 0x1f;
        goto c4;
    b4:
        s.c[i] = d;
        i++;
    c4:
        if (i < 4) goto b4;
        s.f1c = 10;
        break;
    case 1:
        goto c1;
    b1:
        s.c[i] = c;
        i++;
    c1:
        if (i < 4) goto b1;
        s.f1c = 0x1f;
        break;
    case 2:
        z = i;
        goto c2;
    b2:
        s.c[i] = z;
        i++;
    c2:
        if (i < 4) goto b2;
        s.f1c = 0x1f;
        break;
    case 3:
        z = i;
        goto c3;
    b3:
        s.c[i] = z;
        i++;
    c3:
        if (i < 4) goto b3;
        s.f1c = 0x10;
        break;
    }
    s.f20 = 0;
    Graphics_DrawQuadWithVertexColors(&s);
}
