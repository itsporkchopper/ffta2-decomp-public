#include "types.h"

typedef struct {
    s8 state;
    u8 f1;
    u8 idx;
    u8 type;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} Ent;
typedef struct {
    u32 type : 3;
    u32 off : 24;
    u32 top : 5;
    u32 lo : 16;
    u32 hi : 16;
} T;

extern Ent gFileEntries[];

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void FileEntry_ResolvePackedPathInfo(u32 a, u32 *x, u32 *y, u32 *z);

Ent *FileEntry_OpenPacked(u8 *a, u32 b, s32 c, u32 d)
{
    u32 o18;
    u32 o14;
    u32 o10;
    T ta;
    T tb;
    s32 i;
    Ent *e;
    T *pa;
    T *pb;
    MI_CpuFill8(&ta, 0, 8);
    MI_CpuFill8(&tb, 0, 8);
    MI_CpuCopy8(a + 4 + c * 6, &ta, 6);
    MI_CpuCopy8(a + 4 + (c + 1) * 6, &tb, 6);
    pa = &ta;
    pb = &tb;
    e = gFileEntries;
    i = 0;
    goto cond;
body:
    if (e->state == 0) {
        e->idx = i;
        FileEntry_ResolvePackedPathInfo(b, &o18, &o10, &o14);
        e->type = pa->type;
        if (e->type == 0) {
            e->f8 = (pb->off - pa->off) << 2;
            e->fc = 0;
        } else {
            e->f8 = (pb->top + pa->lo) << 7;
            e->fc = o18;
        }
        e->f4 = o10 + (pa->off << 2);
        e->state = 1;
        e->f1c = 0;
        e->f1 = d;
        return e;
    }
    i++;
    e++;
cond:
    if (i < 0x60) goto body;
    return 0;
}
