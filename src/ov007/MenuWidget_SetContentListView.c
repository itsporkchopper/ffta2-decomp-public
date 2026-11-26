#include "types.h"
extern void MenuWidget_RefreshContentListView(void *a);
void MenuWidget_SetContentListView(u8 *a, u32 b) {
    if (b < 4) {
        a[0x87] = b;
        MenuWidget_RefreshContentListView(a);
    }
}
