#include "types.h"
extern void MenuTransition_BackupMenuAndReleaseGraphics(void);
extern void ItemInfo_StartItemViewTask(void);
void MenuTransition_StartItemView(void) {
    MenuTransition_BackupMenuAndReleaseGraphics();
    ItemInfo_StartItemViewTask();
}
