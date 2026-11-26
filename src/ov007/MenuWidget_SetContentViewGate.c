#include "types.h"
typedef struct {
    u8 pad[0x2ec];
    u32 f0 : 1;
    u32 f1 : 1;
} S;
extern void MenuWidget_RefreshContentListView(void *a);
void MenuWidget_SetContentViewGate(S *a, u32 b) {
    if (a != 0) {
        a->f1 = b;
        MenuWidget_RefreshContentListView(a);
    }
}
