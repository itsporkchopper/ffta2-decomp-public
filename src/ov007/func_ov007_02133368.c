#include "types.h"

typedef struct Ent {
    u32 key;
    u32 count;
    u32 vals[6];
} Ent;

extern Ent data_ov007_021421e8[];
extern u32 func_020b4e18(u32 a, u32 b);

BOOL func_ov007_02133368(u32 a, u32 key)
{
    u32 v;
    u32 i, j, n;
    Ent *e;
    Ent *p;
    if (a == 0) {
        return 0;
    }
    v = func_020b4e18(a, 6);
    if (v == key) {
        return 1;
    }
    i = 0;
    e = data_ov007_021421e8;
    goto cond;
body:
    p = &e[i];
    if (key == e[i].key) {
        j = 0;
        n = p->count;
        goto c2;
b2:
        if (v == p->vals[j]) {
            return 1;
        }
        j++;
c2:
        if (j < n) goto b2;
    }
    i++;
cond:
    if (i < 2) goto body;
    return 0;
}
