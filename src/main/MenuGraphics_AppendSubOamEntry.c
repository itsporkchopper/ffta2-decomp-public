#include "sub_oam.h"

extern s32 MenuGraphics_GetSubOamCursor(void);
extern void MenuGraphics_AdvanceSubOamCursor(void);
void MenuGraphics_AppendSubOamEntry(SubOamEntry *oamEntry)
{
    SubOamEntry *subOamBuffer = SubOam_GetBuffer();
    s32 oamIndex = MenuGraphics_GetSubOamCursor();
    SubOamEntry entryCopy = *oamEntry;
    subOamBuffer[oamIndex] = entryCopy;
    MenuGraphics_AdvanceSubOamCursor();
}
