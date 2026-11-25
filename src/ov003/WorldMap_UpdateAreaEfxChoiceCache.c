#include "types.h"

typedef struct { u8 pad[3]; u8 a; u8 b; u8 pad2[3]; } E8;
extern u8 *gWorldMap;
extern u8 *SaveData_GetMetadata(void);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 Rand_NextU32(u32 a);

void WorldMap_UpdateAreaEfxChoiceCache(void)
{
    E8 *e;
    u8 *p = SaveData_GetMetadata();
    if (p[0x40] != p[0x41]) {
        p[0x41] = p[0x40];
        e = *(E8 **)(gWorldMap + 0x13c) + SaveData_GetByteVariable(0x16);
        if (e->a != 0 && Rand_NextU32(0) % 101 <= e->a) {
            *(u32 *)(gWorldMap + 0x8398) = e->b;
        } else {
            *(u32 *)(gWorldMap + 0x8398) = 0;
        }
        p[0x42] = *(u32 *)(gWorldMap + 0x8398);
    } else {
        *(u32 *)(gWorldMap + 0x8398) = p[0x42];
    }
}
