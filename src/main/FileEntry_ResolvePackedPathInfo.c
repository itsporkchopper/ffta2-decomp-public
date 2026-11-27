#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 flag : 1;
    u32 off : 25;
    u32 hi : 6;
    u32 f1 : 17;
    u32 pad1 : 15;
    u32 f2 : 23;
    u32 pad2 : 9;
    u8 pad[0x24];
} L9;
typedef struct {
    u8 *base;
    u32 b;
} E;

extern u8 *gFileEntryPackedPathIndexBuffer[];
extern struct {
    u32 pad;
    u32 f4;
} gFileEntryReadThreadStateAndPathHashSize;

extern s32 strlen(const u8 *s);
extern s32 FileEntry_HashPath(u8 *a, u32 b);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

#define LE32(p) ((u32)(p)[0] + ((u32)(p)[1] << 8) + ((u32)(p)[2] << 16) + ((u32)(p)[3] << 24))

void FileEntry_ResolvePackedPathInfo(u8 *a, u32 *o0, u32 *o1, u32 *o2)
{
    L9 *pl;
    s32 j;
    s32 k;
    u8 *q;
    u8 *p;
    u32 v;
    s32 cnt;
    u32 a1;
    u32 a0;
    u32 lr;
    s32 ok;
    s32 n;
    L9 l;
    s32 idx;
    u32 key;
    pl = &l;
    *(u32 *)((u8 *)pl + 8) = 0;
    n = strlen(a);
    idx = FileEntry_HashPath(a, gFileEntryReadThreadStateAndPathHashSize.f4);
    MI_CpuCopy8(gFileEntryPackedPathIndexBuffer[0] + 8 + (u32)idx * 9, pl, 9);
    if (pl->flag == 0) {
        *o1 = pl->off << 2;
        a1 = pl->f1;
        a0 = pl->hi;
        *o0 = ((a1 << 6) + a0) << 2;
        *o2 = pl->f2 << 2;
        return;
    }
    j = 0;
    p = (u8 *)*(u32 *)gFileEntryPackedPathIndexBuffer + pl->off;
    a1 = pl->f1;
    cnt = gFileEntryPackedPathIndexBuffer[0][pl->off];
    a0 = pl->hi;
    v = (a1 << 6) + a0;
    lr = pl->f2;
    q = p + 1;
    goto cond;
body:
    p = q;
    q += 4;
    if (j != 0) {
        q += 8;
    }
    ok = 1;
    goto chk;
loop:
    k = q[1];
    if (n > k) {
        if (key != a[k]) {
            ok = 0;
        }
    } else {
        ok = 0;
    }
    q += 2;
chk:
    key = q[0];
    if (key != 0) goto loop;
    q += 1;
    if (ok != 0) {
        u32 v0 = LE32(p);
        if (j != 0) {
            u8 *r = p + 4;
            v = LE32(r);
            r = p + 8;
            lr = LE32(r);
        }
        *o1 = v0 << 2;
        *o0 = v << 2;
        *o2 = lr << 2;
        return;
    }
    j++;
cond:
    if (j < cnt) goto body;
}
