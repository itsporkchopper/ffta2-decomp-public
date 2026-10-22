#include "types.h"
typedef struct { u32 a, b, c; } T;
typedef struct { u32 f0; u32 f4; u32 w8; u32 fc; u32 f10; u8 name[0x80]; } D;
typedef struct { u8 pad0[0x20]; T t20; u32 w2c; T t30; u8 *path; u32 isdir; T *out; } F;
extern s32 func_0200ae98(F *, u32);
extern s32 func_0200b028(u8 *, u8 *, u32);
extern void func_0200b138(F *, u32);
s32 func_0200b388(F *f) {
    D d;
    u8 *path = f->path;
    u32 isdir = f->isdir;
    s32 n;
    u32 k;
    u32 term;
    u32 c;
    func_0200ae98(f, 2);
    c = *path;
    if (c != 0) {
        do {
            n = 0;
            goto cond;
        body:
            n++;
        cond:
            term = path[n];
            k = 0;
            if (term != 0 && term != 0x2f && term != 0x5c) k = 1;
            if (k) goto body;
            if (term == 0 && isdir == 0) {
            } else {
                term = 1;
            }
            if (n == 0) return 1;
            if (c == 0x2e) {
                if (n == 1) {
                    path += 1;
                    goto next;
                }
                if ((n == 2) & (path[1] == 0x2e)) {
                    if (*(u16 *)((u8 *)f + 0x24) != 0) func_0200b138(f, *(u32 *)((u8 *)f + 0x2c));
                    path += 2;
                    goto next;
                }
            }
            if (n > 0x7f) return 1;
            *(D **)((u8 *)f + 0x30) = &d;
            *(u32 *)((u8 *)f + 0x34) = 0;
            for (;;) {
                if (func_0200ae98(f, 3) != 0) return 1;
                if (term == d.fc && n == d.f10) {
                    if (func_0200b028(path, d.name, n) == 0) break;
                }
            }
            if (term != 0) {
                f->t30 = *(T *)&d;
                path += n;
                func_0200ae98(f, 2);
            } else {
                if (isdir != 0) return 1;
                {
                    T *o = f->out;
                    u32 a = d.f0;
                    u32 b = d.f4;
                    o->a = a;
                    o->b = b;
                }
                return 0;
            }
        next:
            path += (*path != 0);
            c = *path;
        } while (c != 0);
    }
    if (isdir == 0) return 1;
    *f->out = f->t20;
    return 0;
}
