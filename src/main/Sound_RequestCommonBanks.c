#include "types.h"
extern void Sound_LoadCommonBanks(u32);
void Sound_RequestCommonBanks(u32 m) {
    Sound_LoadCommonBanks(m);
}
