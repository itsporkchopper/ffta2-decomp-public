#include "types.h"

extern struct { u8 pad[0x20]; u32 f20, f24, f28, f2c; } gUiMenuColorCount;
u32 gCommonSoundPlayers[4] = {0};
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

void Sound_RequestCommonBanks(u32 bankMask) {
    Sound_LoadCommonBanks(bankMask);
}

extern u32 SndPlayer_FinishArchiveLoad(u32);
u32 Sound_FinishCommonBankLoads(u32 bankMask) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((bankMask & (1 << i)) && gCommonSoundPlayers[i] != 0) {
        if (SndPlayer_FinishArchiveLoad(gCommonSoundPlayers[i]) == 0) {
            return 0;
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    return 1;
}

extern void SndPlayer_UnloadArchive(u32);
void Sound_UnloadCommonBanks(u32 bankMask) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((bankMask & (1 << i)) && gCommonSoundPlayers[i] != 0) {
        SndPlayer_UnloadArchive(gCommonSoundPlayers[i]);
        gCommonSoundPlayers[i] = 0;
    }
    i++;
cond:
    if (i < 4) goto body;
}

u32 Sound_HasCommonBank(u32 bankMask) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((bankMask & (1 << i)) && gCommonSoundPlayers[i] != 0) {
        return 1;
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
