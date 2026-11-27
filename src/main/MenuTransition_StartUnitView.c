#include "types.h"
extern void MenuTransition_BackupMenuAndReleaseGraphics(void);
extern void ItemInfo_StartUnitViewTask(void);
void MenuTransition_StartUnitView(void) {
    MenuTransition_BackupMenuAndReleaseGraphics();
    ItemInfo_StartUnitViewTask();
}
