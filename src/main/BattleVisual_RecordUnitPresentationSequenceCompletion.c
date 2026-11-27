#include "types.h"
typedef struct { u32 pad : 8; u32 f : 1; } B;
extern B *SaveData_GetSecondaryBlockThunk(void);
extern u8 *Battle_GetContext(void);
extern void MenuWidget_ClearItemRewardCount(void);
extern void MenuWidget_SetEntryResultBonusSelector(u32);
extern void SaveData_SetByteVariable(u32, u32);
extern s32 SaveData_GetByteVariable(u32);
extern void BattleMapObject_RefreshAuxPlayback(void *);
static inline BOOL fl(void) { return (*(volatile u32 *)(Battle_GetContext() + 0xc000 + 0x930) & 8) != 0; }
void BattleVisual_RecordUnitPresentationSequenceCompletion(u8 a)
{
    s32 v;
    if (SaveData_GetSecondaryBlockThunk()->f) return;
    SaveData_GetSecondaryBlockThunk()->f = a;
    if (fl()) MenuWidget_ClearItemRewardCount();
    MenuWidget_SetEntryResultBonusSelector(0);
    SaveData_SetByteVariable(0x171, 0);
    v = SaveData_GetByteVariable(0x192) + 1;
    if (v > 0x64) v = 0x64;
    SaveData_SetByteVariable(0x192, (u8)v);
    BattleMapObject_RefreshAuxPlayback(Battle_GetContext() + 0xc400 + 0x328);
}
