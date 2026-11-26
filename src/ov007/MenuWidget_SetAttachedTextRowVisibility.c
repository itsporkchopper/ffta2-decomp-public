#include "types.h"
typedef struct {
    u8 pad[0x2ec];
    u32 f0 : 1;
    u32 f1 : 1;
    s32 f2 : 1;
    u8 pad2[0x3fc - 0x2f0];
    void *p3fc;
} S;
extern void MenuWidget_SetTextRowChildVisibility(void *a, s32 b);
void MenuWidget_SetAttachedTextRowVisibility(S *a, u32 b) {
    if (a->p3fc != 0) {
        a->f2 = b;
        MenuWidget_SetTextRowChildVisibility(a->p3fc, a->f2);
    }
}
