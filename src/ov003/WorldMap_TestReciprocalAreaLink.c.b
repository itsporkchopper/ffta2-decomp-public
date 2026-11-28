#include "types.h"
typedef struct { u8 pad0; u8 first; u8 last; u8 pad3[5]; } A8;
typedef struct { u8 pad[3]; u8 link; u8 pad2[20]; } B18;
typedef struct { u8 pad[0x13c]; A8 *a; B18 *b; } St;
extern St *gWorldMap;
extern u32 WorldMap_GetNodeSaveFlag4E0(u32 x);
#pragma opt_strength_reduction off
BOOL WorldMap_TestReciprocalAreaLink(s32 p, s32 q) {
    s32 i;
    A8 *pa;
    p = p + 1;
    q = q + 1;
    pa = &gWorldMap->a[p];
    i = pa->first;
    goto cond;
body:
    {
        if (WorldMap_GetNodeSaveFlag4E0(i) != 0) {
            B18 *b = gWorldMap->b;
            u32 l = b[i].link;
            if (l != 0 && l == q) {
                volatile A8 *pb = &gWorldMap->a[l];
                s32 j;
                j = pb->first;
                goto cond2;
            body2:
                {
                    u32 r = b[j].link;
                    if (r != 0 && p == r) return 1;
                }
                j++;
            cond2:
                if (j <= pb->last) goto body2;
            }
        }
    }
    i++;
cond:
    if (i <= pa->last) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
