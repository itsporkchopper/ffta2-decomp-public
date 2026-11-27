#include "types.h"

typedef struct { u8 a, b, c, d, e, f, g, h; } Ent;
typedef struct { u32 f0; u8 pad[4]; u8 n; u8 p9[3]; Ent e[1]; } Tab;
typedef struct { u8 a, b, c; } Key;

typedef struct {
    u8 p0[6];
    u8 b6;
    u8 p7;
    u32 f8;
    u8 pc[4];
} Slot;

typedef struct {
    u8 p0[4];
    s16 h4, h6, h8, ha;
    u8 pc[4];
    s16 h10, h12, h14, h16;
    Slot sl[2];
    u8 f38;
    u8 p39[7];
    u32 flags;
    u8 p44[3];
    u8 f47;
} G0;

typedef struct {
    u32 f0;
    u8 p4[0x40];
    u8 f44, f45, f46, f47;
} Dummy;

extern G0 *gScene3DEnvironmentContextPointerStorage;
extern void MI_CpuFill8(void *, s32, s32);
extern void Color_ResetRgbaToWhite(void *);
extern s32 Map_GetViewBounds(void *);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL Scene3D_InitializeEnvironmentContext(void *a, Tab *t, Key *k)
{
    s32 i;
    u32 z;
    Slot *s;
    Ent *e;
    s32 n;

    gScene3DEnvironmentContextPointerStorage = a;
    MI_CpuFill8(a, 0, 0x98);
    i = 0;
    z = 0;
    *(Tab **)gScene3DEnvironmentContextPointerStorage = t;
    ((u8 *)gScene3DEnvironmentContextPointerStorage)[0x44] = 0;
    goto c0;
b0:
    s = &gScene3DEnvironmentContextPointerStorage->sl[i];
    s->f8 = z;
    Color_ResetRgbaToWhite(s->pc);
    s->b6 = 0x1f;
    i++;
c0:
    if (i < 2) goto b0;
    gScene3DEnvironmentContextPointerStorage->flags |= 0x20;
    gScene3DEnvironmentContextPointerStorage->flags |= 0x40;
    gScene3DEnvironmentContextPointerStorage->f38 = 0xff;
    if (Map_GetViewBounds((u8 *)gScene3DEnvironmentContextPointerStorage + 4) == 0) {
        gScene3DEnvironmentContextPointerStorage->h4 = 0x100;
        gScene3DEnvironmentContextPointerStorage->h6 = 0;
        gScene3DEnvironmentContextPointerStorage->h8 = 0x300;
        gScene3DEnvironmentContextPointerStorage->ha = 0x200;
    }
    i = 0;
    gScene3DEnvironmentContextPointerStorage->h10 = gScene3DEnvironmentContextPointerStorage->h4;
    gScene3DEnvironmentContextPointerStorage->h12 = gScene3DEnvironmentContextPointerStorage->h6;
    gScene3DEnvironmentContextPointerStorage->h14 = gScene3DEnvironmentContextPointerStorage->h8;
    gScene3DEnvironmentContextPointerStorage->h16 = gScene3DEnvironmentContextPointerStorage->ha;
    gScene3DEnvironmentContextPointerStorage->f47 = i;
    if (t == 0) {
        return i;
    }
    n = t->n;
    if (n == 0) goto out;
    e = t->e;
    goto c1;
b1:
    if (k->c == 0xff && e->g != 0xff) goto nx;
    if (e->g != 0xff && e->g != k->c) goto nx;
    if (e->a == k->a && e->b == k->b) {
        ((u8 *)gScene3DEnvironmentContextPointerStorage)[0x45] = i;
        goto done;
    }
nx:
    i++;
    e++;
c1:
    if (i < n) goto b1;
done:
    if (i >= t->n) goto out;
    ((u8 *)gScene3DEnvironmentContextPointerStorage)[0x44] = 1;
    return 1;
out:
    return 0;
}
