#include "types.h"

typedef struct Ent {
    u16 id;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u16 pad6;
    u8 rest[0x18];
} Ent;

typedef struct Sm {
    u8 pad0[4];
    u16 ids[8];
    u32 pad14;
    u32 pad18;
} Sm;

extern u8 data_ov007_02142970[];
extern s32 ClanPub_CopyEntryPrefixes(u32 a, Ent *buf, u32 n);
extern s32 func_020f5b00(u32 a, Sm *s);
extern void func_ov007_0213e348(Ent *e, u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

typedef struct Fl { s32 b0 : 1; s32 b1 : 1; } Fl;

#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 MenuWidget_CollectEntryPreviews(u32 a, Ent *out)
{
    Sm sm;
    Ent buf[4];
    Ent *sb;
    u32 o;
    s32 n;
    s32 i;
    Ent *d;
    Ent *s;
    u32 z;
    u16 *ids;

    i = 0;
    if (*data_ov007_02142970 == 2) {
        n = ClanPub_CopyEntryPrefixes(a, buf, 4);
        sb = buf;
        z = i;
        goto c1;
    b1:
        d = out + i;
        s = sb + i;
        o = i << 5;
        MI_CpuFill8(d, z, 0x20);
        *(u16 *)((u8 *)out + o) = *(u16 *)((u8 *)sb + o);
        d->b2 = s->b2;
        d->b3 = s->b3;
        d->b4 = s->b4;
        d->b5 = s->b5;
        MI_CpuCopy8(s->rest, d->rest, 0x18);
        i++;
    c1:
        if (i < n) goto b1;
    } else {
        n = func_020f5b00(a, &sm);
        if (((Fl *)&sm.pad14)->b1 != 0) n = 1;
        ids = sm.ids;
        goto c2;
    b2:
        func_ov007_0213e348(out + i, ids[i]);
        i++;
    c2:
        if (i < n) goto b2;
    }
    return n;
}
