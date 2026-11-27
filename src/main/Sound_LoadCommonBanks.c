#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, f24, f28, f2c; } gUiMenuColorCount;
extern u32 gCommonSoundPlayers[];
extern char gSoundMenuCommonBankArchiveNameStorage[], gSoundBattleCommonBankArchiveNameStorage[], gSoundAlternateMenuBankArchiveNameStorage[], gSoundAutoLoadCommonBankArchiveNameStorage[];
extern u32 Sound_LoadCommonArchive(void *, u32, u32);
void Sound_LoadCommonBanks(u32 m) {
    void *s = 0;
    u32 k = 0;
    if (m & 1) {
        if (gUiMenuColorCount.f20 == 0) {
            gUiMenuColorCount.f20 = Sound_LoadCommonArchive(gSoundMenuCommonBankArchiveNameStorage, 0, 0);
        }
        m &= ~1;
    }
    if (m & 6) {
        if (gUiMenuColorCount.f24 != 0 || gUiMenuColorCount.f28 != 0) {
            m &= ~6;
        }
    }
    if (m & 0xe) {
        if (gUiMenuColorCount.f2c != 0) {
            m &= ~8;
        }
    }
    if (m & 2) {
        s = gSoundBattleCommonBankArchiveNameStorage;
        k = 1;
    } else if (m & 4) {
        s = gSoundAlternateMenuBankArchiveNameStorage;
        k = 2;
    } else if (m & 8) {
        s = gSoundAutoLoadCommonBankArchiveNameStorage;
        k = 3;
    }
    if (k == 0) {
        return;
    }
    if (gCommonSoundPlayers[k] != 0) {
        return;
    }
    gCommonSoundPlayers[k] = Sound_LoadCommonArchive(s, 1, k);
}
