#include "types.h"

typedef struct {
    u32 lo : 8;
    u32 pad : 8;
    u32 mid : 8;
} Fl;

typedef struct {
    u16 h0;
    u16 h2;
    u32 w4;
} E;

typedef struct {
    u8 pad[0x20];
    u32 pad0 : 5;
    u32 b5 : 1;
    u32 pad1 : 2;
    u32 b8 : 1;
} Rec;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *w, s32 k);
extern u16 func_020b6f68(s32 n, void *out, void *w, Fl *f);
extern Rec *AbilityData_GetRecord(s32 id);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

static inline BOOL c20(void *w)
{
    return (Unit_GetProperty(w, 8) & 0x20) != 0;
}

s32 func_020b7504(s32 n, E *out, void *w, Fl *f)
{
    s32 j;
    s32 found;
    E *tmp;
    s32 i;
    s32 total;
    s32 cnt;
    Rec *rec;
    s32 half;

    tmp = 0;
    if (n <= 0) {
        return 0;
    }
    if (out != 0) {
        MI_CpuFill8(out, 0, n << 3);
        tmp = out + n / 2;
    }
    if (isz(w) || c20(w)) {
        return 0;
    }
    half = n / 2;
    total = func_020b6f68((s16)half, tmp, w, f);
    cnt = 0;
    i = 0;
    goto icond;
ibody:
    rec = AbilityData_GetRecord(tmp[(u32)i].h0);
    if (f->mid == 1) {
        if (!rec->b8) goto next;
        found = 0;
        j = 0;
        goto jcond;
    jbody:
        if (out[j].h0 == tmp[i].h0) {
            found = 1;
            goto jdone;
        }
        j++;
    jcond:
        if (j < cnt) goto jbody;
    jdone:
        if (found != 0) goto next;
    } else if (f->mid == 0) {
        if (!rec->b5) goto next;
    }
    if (cnt == half) goto done;
    if (out != 0) {
        out[cnt] = tmp[i];
    }
    cnt = (u16)(cnt + 1);
next:
    i++;
icond:
    if (i < total) goto ibody;
done:
    if (tmp != 0) {
        MI_CpuFill8(tmp, 0, half << 3);
    }
    return cnt;
}
