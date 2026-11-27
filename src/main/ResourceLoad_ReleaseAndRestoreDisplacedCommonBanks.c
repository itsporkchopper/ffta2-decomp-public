#include "types.h"
#pragma opt_strength_reduction off

typedef struct P { u8 type; u8 b; u16 pad; u32 v; } P;
typedef struct E { u8 type; u8 p1; u8 st; u8 p3; u32 v; u32 w; u32 x; } E;
typedef struct O {
    u8 pad0[0x7c];
    u32 f7c;
    u32 f80_0 : 1;
    u32 f80_1 : 1;
    u32 rest : 30;
    u8 f84;
    u8 f85;
} O;

extern void ResourceLoad_Cleanup(O *o);
extern void UiObj_Destroy(O *o);
extern O *ResourceLoad_StartWithPayload(P *p, u32 n, u32 b, u32 c);

O *ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(O *o)
{
    P buf[4];
    u8 cnt = 0;
    u32 key;
    E *t;
    s32 i;
    O *r;
    if (o == 0) return 0;
    if (o->f84 != 1) {
        o->f80_0 = 1;
        return 0;
    }
    i = cnt;
    key = o->f7c;
    goto cond;
body:
    t = (E *)((u8 *)o + 0x94);
    {
        E *e = &t[i];
        if (t[i].type == 9 && e->x != 0) {
            if (cnt < 4) {
                *(u8 *)((u8 *)buf + cnt * 8) = 9;
                *(u8 *)((u8 *)buf + 1 + cnt * 8) = e->st;
                *(u32 *)((u8 *)buf + 4 + cnt * 8) = e->x;
            }
            cnt++;
        }
    }
    i++;
cond:
    if (i < o->f85) goto body;
    ResourceLoad_Cleanup(o);
    UiObj_Destroy(o);
    if (cnt == 0) return 0;
    r = ResourceLoad_StartWithPayload(buf, cnt, key, 0);
    if (r == 0) return 0;
    r->f80_1 = 1;
    return r;
}
