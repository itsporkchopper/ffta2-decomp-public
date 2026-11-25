#include "types.h"

extern u8 *gWorldMap;
extern void TextObject_DestroyById(s32);

void WorldMap_DestroyNodeLabel(s32 a)
{
    if (*(s16 *)(gWorldMap + 0x8388) == -1) return;
    TextObject_DestroyById(*(s16 *)(gWorldMap + 0x8388));
    *(s16 *)(gWorldMap + 0x8388) = -1;
    if (a != 0) {
        *(s16 *)(gWorldMap + 0x10a) = -1;
    }
}
