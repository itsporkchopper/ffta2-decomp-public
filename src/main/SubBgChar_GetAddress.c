#include "types.h"
typedef struct { u32 baseOffset, sizeBytes, freeRegions, allocatedRegions, heapId; } E;
extern E gSubBgCharacterHeaps[];
extern u32 G2S_GetBG0CharPtr(void);
extern u32 G2S_GetBG1CharPtr(void);
extern u32 G2S_GetBG2CharPtr(void);
extern u32 G2S_GetBG3CharPtr(void);
u32 SubBgChar_GetAddress(u32 bgIndex, u32 byteOffset) {
    u32 address = 0;
    switch (bgIndex) {
    case 0: address = byteOffset + gSubBgCharacterHeaps[bgIndex].baseOffset + G2S_GetBG0CharPtr(); break;
    case 1: address = byteOffset + gSubBgCharacterHeaps[bgIndex].baseOffset + G2S_GetBG1CharPtr(); break;
    case 2: address = byteOffset + gSubBgCharacterHeaps[bgIndex].baseOffset + G2S_GetBG2CharPtr(); break;
    case 3: address = byteOffset + gSubBgCharacterHeaps[bgIndex].baseOffset + G2S_GetBG3CharPtr(); break;
    }
    return address;
}
