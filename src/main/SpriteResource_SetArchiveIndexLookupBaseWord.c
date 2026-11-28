#include "types.h"

extern u32 gSpriteResourceArchiveIndexLookupBase;

void SpriteResource_SetArchiveIndexLookupBaseWord(u32 archiveIndexLookupBaseWord)
{
    gSpriteResourceArchiveIndexLookupBase = archiveIndexLookupBaseWord;
}
