#include "types.h"

typedef struct {
    u32 pad8;
} Q;

typedef struct {
    u8 pad[8];
    u32 f8;
} B;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    B *fc;
    u32 f10;
    u16 f14;
} G;

extern G *gItemMenuAbilityPreviewContext;
extern B *Task_Create(u32 a, void *f, u32 b, u32 c);
extern void ItemMenu_RunAbilityPreviewTask(void);

void ItemMenu_StartAbilityPreviewTask(u16 v)
{
    G *g = gItemMenuAbilityPreviewContext;
    if (g == 0) {
        return;
    }
    g->f14 = v;
    if (g->fc != 0) {
        return;
    }
    g->fc = Task_Create(5, ItemMenu_RunAbilityPreviewTask, 0, 0xb1);
    g->fc->f8 = 0;
}
