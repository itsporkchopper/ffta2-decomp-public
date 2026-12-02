#include "world_map_state.h"
#include "save_data.h"
extern WorldMapState *gWorldMap;
extern SaveMetadata *SaveData_GetMetadata(void);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 Rand_NextU32(u32 a);

void WorldMap_UpdateAreaEfxChoiceCache(void)
{
    WorldMapAreaNodeRange *currentAreaRange;
    SaveMetadata *saveMetadata = SaveData_GetMetadata();
    if (saveMetadata->calendarDayIndex != saveMetadata->areaEfxChoiceDayIndex) {
        saveMetadata->areaEfxChoiceDayIndex = saveMetadata->calendarDayIndex;
        currentAreaRange = gWorldMap->areaNodeRanges + SaveData_GetByteVariable(0x16);
        if (currentAreaRange->efxChancePercent != 0 && Rand_NextU32(0) % 101 <= currentAreaRange->efxChancePercent) {
            gWorldMap->areaEfxChoice = currentAreaRange->efxChoice;
        } else {
            gWorldMap->areaEfxChoice = 0;
        }
        saveMetadata->cachedAreaEfxChoice = ((u32)gWorldMap->areaEfxChoice);
    } else {
        gWorldMap->areaEfxChoice = saveMetadata->cachedAreaEfxChoice;
    }
}
