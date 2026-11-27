#include "types.h"

extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u32 BattleMapObject_IsTileAuxPlaybackAllowed(u32 *);
extern void BattleMapObject_EnableAllTileAuxPlaybackOverrides(u8 *);
extern void BattleMapObject_RefreshAuxPlayback(u8 *);
extern u8 *Battle_GetContext(void);
extern s32 ScriptVm_DispatchBuiltin(void *, u32);
extern const char gBattleMapObjectReadTileDataLowNibblesArgumentFormat[];
extern const char gBattleMapObjectReadTileDataNibbleTwoArgumentFormat[];
extern const char gBattleMapObjectReadTileDataNibbleThreeArgumentFormat[];
extern const char gBattleMapObjectReadTileDataBitSixteenArgumentFormat[];
extern const char gBattleMapObjectIsTileAuxPlaybackAllowedArgumentFormat[];
extern const char gBattleMapObjectReadTileDataHighByteArgumentFormat[];

typedef struct {
    u32 f0 : 4;
    u32 f4 : 4;
    u32 f8 : 4;
    u32 f12 : 4;
    u32 f16 : 4;
    u32 f20 : 4;
    u32 f24 : 4;
    u32 f28 : 4;
} Bits;

typedef struct {
    u32 pad : 16;
    u32 f16 : 1;
} Bit16;

typedef struct {
    u32 pad[0x82];
    u32 f208;
} Self;

s32 BattleMapObject_DispatchScriptBuiltin(Self *self, u32 id)
{
    Bits *p20;
    u32 *p1c;
    u32 *p18;
    Bits *a;
    Bits *b;
    Bit16 *c;
    u32 *d;
    u32 *e;

    u32 t = id - 0xc00;
    switch (t) {
    case 0:
        ScriptVm_ReadArguments(self, gBattleMapObjectReadTileDataLowNibblesArgumentFormat, &p20, &p1c, &p18);
        *p1c = p20->f0;
        *p18 = p20->f4;
        return 2;
    case 1:
        ScriptVm_ReadArguments(self, gBattleMapObjectReadTileDataNibbleTwoArgumentFormat, &a);
        self->f208 = a->f8;
        return 2;
    case 2:
        ScriptVm_ReadArguments(self, gBattleMapObjectReadTileDataNibbleThreeArgumentFormat, &b);
        self->f208 = b->f12;
        return 2;
    case 3:
        ScriptVm_ReadArguments(self, gBattleMapObjectReadTileDataBitSixteenArgumentFormat, &c);
        self->f208 = c->f16;
        return 2;
    case 4:
        ScriptVm_ReadArguments(self, gBattleMapObjectIsTileAuxPlaybackAllowedArgumentFormat, &d);
        self->f208 = BattleMapObject_IsTileAuxPlaybackAllowed(d);
        return 2;
    case 5:
        ScriptVm_ReadArguments(self, gBattleMapObjectReadTileDataHighByteArgumentFormat, &e);
        self->f208 = (*e) >> 24;
        return 2;
    case 6:
        BattleMapObject_EnableAllTileAuxPlaybackOverrides(Battle_GetContext() + 0xc728);
        return 2;
    case 7:
        BattleMapObject_RefreshAuxPlayback(Battle_GetContext() + 0xc728);
        return 2;
    default:
        return ScriptVm_DispatchBuiltin(self, id);
    }
}
