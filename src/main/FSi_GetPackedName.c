#include "types.h"
u32 FSi_GetPackedName(u8 *name, s32 nameLength) {
    u32 packedName = 0;
    if (nameLength <= 3) {
        s32 i;
        for (i = 0; i < nameLength; i++) {
            u32 character = name[i];
            u32 foldedCharacter;
            if (character == 0) break;
            foldedCharacter = character - 0x41;
            if (foldedCharacter <= 0x19) foldedCharacter += 0x61;
            else foldedCharacter += 0x41;
            packedName |= foldedCharacter << (i * 8);
        }
    }
    return packedName;
}
