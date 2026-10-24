#include "types.h"
typedef struct Node { s16 v; u8 p2; u8 flag; struct Node *kid[8]; } Node;
extern u8 *data_ov003_0213f0a0;
extern void func_02011e04(void *a, void *b);
#define D (*(s32 *)(data_ov003_0213f0a0 + 0x7df4))
#define MX (*(s32 *)(data_ov003_0213f0a0 + 0x7df0))
void func_ov003_0213c898(Node *n, s32 arg) {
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
            data_ov003_0213f0a0[D + 0x7e18] = n->kid[i]->v;
            D++;
            func_ov003_0213c898(n->kid[i], arg);
            found = 1;
            D = saved;
        }
    }
    i++;
cond:
    if (i < 8) goto body;
    if (found) return;
    if (n->flag == 0) return;
    { s32 dd = *(volatile s32 *)(data_ov003_0213f0a0 + 0x7df4); if (MX > dd) {
        func_02011e04(data_ov003_0213f0a0 + 0x7df8, data_ov003_0213f0a0 + 0x7e18);
        MX = D;
    } }
}
