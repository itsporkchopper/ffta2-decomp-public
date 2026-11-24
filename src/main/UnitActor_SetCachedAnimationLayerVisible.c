#include "types.h"

extern void *List_FindByKey(void *a, u32 k);

typedef struct {
    u16 w;
    u8 pad[0x42];
} E;

typedef struct {
    u8 pad[0x10];
    u8 *rec;
} P;

typedef struct {
    u8 pad[0x78];
    void *f78;
    void *f7c;
} S;

void UnitActor_SetCachedAnimationLayerVisible(S *s, u16 a, u32 b, u32 idx, u32 flag)
{
    u32 key = b | (a << 16);
    P *p = List_FindByKey(s->f7c, key);
    if (p != 0) {
        if (flag != 0) {
            ((E *)(p->rec + 0x66))[idx].w &= ~4;
        } else {
            ((E *)(p->rec + 0x66))[idx].w |= 4;
        }
    }
    p = List_FindByKey(s->f78, key);
    if (p == 0) return;
    if (flag != 0) {
        ((E *)(p->rec + 0x66))[idx].w &= ~4;
    } else {
        ((E *)(p->rec + 0x66))[idx].w |= 4;
    }
}
