#include "types.h"

typedef struct {
    u32 a;
    u16 b;
    u16 c;
    u32 d;
} L;

typedef struct P {
    u8 pad0[0x1c];
    u32 flags;
} P;

typedef struct O {
    u8 pad0[8];
    u32 f8;
    u8 padc[0x24];
    L l30;
    u8 *f3c;
    u32 f40;
    u32 f44;
} O;

extern L gFsCurrentDirectory;
extern P *FS_FindArchive(u8 *, u32);
extern u32 FSi_SendCommand(O *, u32);

static inline BOOL chk(P *p)
{
    switch (p->flags & 2) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

u32 FSi_FindPath(O *o, u8 *path, u32 x, u32 y)
{
    L l;
    s32 i;
    P *p;

    if (path[0] == '/' || path[0] == '\\') {
        l.b = 0;
        l.a = gFsCurrentDirectory.a;
        l.d = 0;
        l.c = 0;
        path++;
    } else {
        l = gFsCurrentDirectory;
        i = 0;
        do {
            u32 c = path[i];
            if (c == 0 || c == '/' || c == '\\') {
                break;
            }
            if (c == ':') {
                p = FS_FindArchive(path, i);
                if (p == 0) {
                    return 0;
                }
                if (!chk(p)) {
                    return 0;
                }
                l.a = (u32)p;
                l.d = 0;
                l.c = 0;
                l.b = 0;
                path += i + 1;
                if (*path == '/' || *path == '\\') {
                    path++;
                }
                break;
            }
            i++;
        } while (i <= 3);
    }
    o->f8 = l.a;
    o->f3c = path;
    o->l30 = l;
    if (y != 0) {
        o->f40 = 1;
        o->f44 = y;
    } else {
        o->f40 = 0;
        o->f44 = x;
    }
    return FSi_SendCommand(o, 4);
}
