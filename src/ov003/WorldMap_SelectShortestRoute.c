#include "types.h"
#pragma opt_propagation off
typedef struct Node { s16 v; u8 p2; u8 flag; struct Node *kid[8]; } Node;
extern u8 *gWorldMap;
extern void *memcpy(void *a, void *b, u32 n);
#define D (*(s32 *)(gWorldMap + 0x7df4))
#define MX (*(s32 *)(gWorldMap + 0x7df0))
void WorldMap_SelectShortestRoute(Node *n, s32 arg) {
    s32 i;
    s32 saved;
    s32 found;
    found = 0;
    i = 0;
    saved = D;
    goto cond;
body:
    {
        if (n->kid[i] != 0) {
            gWorldMap[D + 0x7e18] = n->kid[i]->v;
            D++;
            WorldMap_SelectShortestRoute(n->kid[i], arg);
            found = 1;
            D = saved;
        }
    }
    i++;
cond:
    if (i < 8) goto body;
    if (found) return;
    if (n->flag == 0) return;
    { s32 dd = D; if (MX > dd) {
        memcpy(gWorldMap + 0x7df8, gWorldMap + 0x7e18, dd);
        MX = D;
    } }
}
