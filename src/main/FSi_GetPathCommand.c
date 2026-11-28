#include "types.h"
typedef struct { u32 f0; u16 h4; u16 h6; u32 w8; u32 fc; u32 f10; u8 name[0x80]; } D;
typedef struct { u32 f0; } P;
typedef struct F F;
struct F {
    u8 pad0[8];
    P *p;
    u32 flags;
    u8 pad10[0x10];
    u32 w20;
    u16 h24;
    u8 pad26[6];
    u32 w2c;
    u8 *w30;
    u32 w34;
    u16 h38;
    u16 h3a;
    u8 pad3c[0xc];
    D d;
};
extern u8 gFsArchivePathSeparatorStorage[];
extern void FS_InitFile(F *);
extern void FSi_SeekDirDirect(F *, u32);
extern s32 FSi_TranslateCommand(F *, u32);
extern void MI_CpuCopy8(void *, void *, u32);
static inline BOOL fl(F *o, u32 m) { switch (o->flags & m) { default: return 1; case 0: return 0; } }
#pragma opt_propagation off
s32 FSi_GetPathCommand(F *o) {
    P *p = o->p;
    F l;
    u32 h;
    u32 key;
    u32 i;
    u32 cnt;
    u32 off;
    u32 sz;
    u32 r7;
    u32 r8;
    u32 r4;
    u8 *buf;
    FS_InitFile(&l);
    l.p = o->p;
    if (fl(o, 0x20)) {
        h = o->h24;
        key = 0x10000;
    } else {
        key = o->w20;
        if (o->h38 != 0) {
            h = o->h3a;
        } else {
            i = 0;
            cnt = 0;
            h = 0x10000;
            do {
                FSi_SeekDirDirect(&l, i);
                if (i == 0) cnt = l.w2c;
                l.w30 = (u8 *)&l.d;
                l.w34 = 1;
                if (FSi_TranslateCommand(&l, 3) == 0) {
                    for (;;) {
                        if (l.d.fc == 0 && *(u32 *)&l.d.h4 == key) {
                            h = l.h24;
                            break;
                        }
                        if (FSi_TranslateCommand(&l, 3) != 0) break;
                    }
                }
                if (h != 0x10000) break;
                i++;
            } while (i < cnt);
        }
    }
    if (h == 0x10000) {
        o->h38 = 0;
        return 1;
    }
    if (o->h38 == 0) {
        u32 z = 0;
        u32 x = p->f0;
        if (x <= 0xff) r8 = z + 1;
        else if (x <= 0xff00) r8 = z + 2;
        else r8 = z + 3;
        r8 += 2;
        if (key != 0x10000) r8 += l.d.f10;
        r7 = h;
        if (h != 0) {
            FSi_SeekDirDirect(&l, h);
            do {
                FSi_SeekDirDirect(&l, l.w2c);
                l.w30 = (u8 *)&l.d;
                l.w34 = 1;
                if (FSi_TranslateCommand(&l, 3) == 0) {
                    for (;;) {
                        if (l.d.fc != 0 && l.d.h4 == r7) {
                            r8 += l.d.f10 + 1;
                            break;
                        }
                        if (FSi_TranslateCommand(&l, 3) != 0) break;
                    }
                }
                r7 = l.h24;
            } while (r7 != 0);
        }
        o->h38 = r8 + 1;
        o->h3a = h;
    }
    buf = o->w30;
    if (buf == 0) return 0;
    r4 = o->h38;
    if (o->w34 < r4) return 1;
    off = 0;
    {
        u32 x = p->f0;
        if (x <= 0xff) sz = 1;
        else if (x <= 0xff00) sz = 2;
        else sz = 3;
    }
    MI_CpuCopy8(p, buf, sz);
    MI_CpuCopy8(gFsArchivePathSeparatorStorage, buf + (off + sz), 2);
    FSi_SeekDirDirect(&l, h);
    if (key != 0x10000) {
        u32 n;
        l.w30 = (u8 *)&l.d;
        l.w34 = 0;
        if (FSi_TranslateCommand(&l, 3) == 0) {
            for (;;) {
                if (l.d.fc == 0 && *(u32 *)&l.d.h4 == key) break;
                if (FSi_TranslateCommand(&l, 3) != 0) break;
            }
        }
        n = l.d.f10 + 1;
        MI_CpuCopy8(l.d.name, buf + r4 - n, n);
        r4 -= n;
    } else {
        *(buf + r4 - 1) = 0;
        r4 -= 1;
    }
    if (h != 0) {
        do {
            FSi_SeekDirDirect(&l, l.w2c);
            l.w30 = (u8 *)&l.d;
            l.w34 = 0;
            buf[r4 - 1] = 0x2f;
            r4 -= 1;
            if (FSi_TranslateCommand(&l, 3) == 0) {
                for (;;) {
                    if (l.d.fc != 0 && l.d.h4 == h) {
                        h = l.d.f10;
                        MI_CpuCopy8(l.d.name, buf + r4 - h, h);
                        r4 -= h;
                        break;
                    }
                    if (FSi_TranslateCommand(&l, 3) != 0) break;
                }
            }
            h = l.h24;
        } while (h != 0);
    }
    return 0;
}
