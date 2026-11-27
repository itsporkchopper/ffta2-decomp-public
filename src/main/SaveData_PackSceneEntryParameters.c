#include "types.h"

typedef struct { u32 a : 12; u32 b : 10; u32 c : 2; u32 d : 8; } DG;
typedef struct {
    u16 h[8];
    DG g[4];
    u8 b20;
    u8 b21;
    u8 b22;
    u8 pad;
} D;
typedef struct { u16 a; u16 b; u8 c; u8 d; } SG;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad[0x32];
    SG g[4];
    u8 pad2[0x12];
    u8 b5e;
    u8 pad3[3];
    u8 b62;
} S;

extern void MI_CpuFill8(void *, s32, s32);
extern S *SystemData_GetMenuEntryDefinition(u32);
extern void MenuWidget_DecodeEntryResultValues(S *, void *, s32);
extern s32 MenuWidget_HasEntryResultValues(void *);

#pragma opt_lifetimes off
#pragma opt_propagation off
void SaveData_PackSceneEntryParameters(D *d, S *s)
{
    u8 tmp[0x20];
    u16 i;
    u8 cnt;
    S *p;
    u16 t;

    cnt = 0;
    if (d == 0 || s == 0) {
        return;
    }
    i = d->b22;
    MI_CpuFill8(d, 0, 0x24);
    d->b22 = i;
    if (s->b1 == 0) {
        p = s;
    } else {
        if (s->b62 != 0) {
            d->b21 |= 8;
        }
        i = 0;
        goto c1;
b1:
        p = SystemData_GetMenuEntryDefinition(i);
        if (p->b1 == s->b1) {
            d->h[cnt] = i;
            cnt++;
            if (cnt > 8) {
                goto e1;
            }
        }
        i++;
c1:
        if (i < 0x200) goto b1;
e1:
        i = 0;
        goto c2;
b2:
        if (SystemData_GetMenuEntryDefinition(d->h[i])->b0 != 5) {
            if (i != 0) {
                t = d->h[0];
                d->h[0] = d->h[i];
                d->h[i] = t;
            }
            goto e2;
        }
        i++;
c2:
        if (i < 8) goto b2;
e2:
        p = SystemData_GetMenuEntryDefinition(d->h[0]);
    }
    d->g[0].a = p->g[0].a;
    d->g[0].b = p->g[0].b;
    d->g[0].c = p->g[0].c;
    d->g[0].d = p->g[0].d;
    d->g[1].a = p->g[1].a;
    d->g[1].b = p->g[1].b;
    d->g[1].c = p->g[1].c;
    d->g[1].d = p->g[1].d;
    d->g[2].a = p->g[2].a;
    d->g[2].b = p->g[2].b;
    d->g[2].c = p->g[2].c;
    d->g[2].d = p->g[2].d;
    d->g[3].a = p->g[3].a;
    d->g[3].b = p->g[3].b;
    d->g[3].c = p->g[3].c;
    d->g[3].d = p->g[3].d;
    d->b20 = s->b5e;
    MenuWidget_DecodeEntryResultValues(p, tmp, 1);
    if (MenuWidget_HasEntryResultValues(tmp) == 0) {
        d->b21 |= 1;
    }
    switch (s->b0) {
    case 3:
        d->b21 |= 2;
        break;
    case 4:
        d->b21 |= 4;
        break;
    }
}
